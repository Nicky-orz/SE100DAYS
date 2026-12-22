#include "bot.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * 初始化 QQ Bot 多群缓存管理器。
 *
 * @param bot        Bot 指针
 * @param pool       共享定长内存池指针
 * @param num_groups 群聊总数 K
 */
void bot_init(Bot *bot, Pool *pool, int num_groups) {
    bot->pool = pool;
    bot->num_groups = num_groups;
    bot->groups = (Group *)malloc((size_t)num_groups * sizeof(Group));
    for (int i = 0; i < num_groups; i++) {
        list_init(&bot->groups[i].blocks);
        bot->groups[i].msg_count = 0;
    }
    list_init(&bot->global_list);
    bot->evicted_blocks = 0;
}

/**
 * 销毁 Bot：清空所有群的消息块，释放 groups 数组并将 num_groups 置 0。
 *
 * @param bot Bot 指针
 */
void bot_destroy(Bot *bot) {
    for (int i = 0; i < bot->num_groups; i++)
        bot_clear(bot, i);
    free(bot->groups);
    bot->num_groups = 0;
}

/**
 * 群 gid 收到一条来自 uid、内容为 text 的消息。
 *
 * 规则：
 * 1. 若群 gid 的尾块不存在或已满，则申请新块：
 *    - 先尝试 pool_alloc(bot->pool)；
 *    - 若池满返回 NULL，则从 bot->global_list 头部取出最老的 MsgBlock：
 *      将其同时从 global_list 和其原所属群的 blocks 链表中摘除，
 *      扣除原群的消息数，evicted_blocks 加 1，并直接复用该块；
 *    - 初始化新块的 group_id、head = 0、tail = 0，并将其分别尾插到
 *      群 gid 的 blocks 链表和 bot->global_list。
 * 2. 将消息写入尾块的 msgs[tail++]，并递增群 gid 的 msg_count。
 *
 * @param bot  Bot 指针
 * @param gid  群聊编号
 * @param uid  发送者编号
 * @param text 消息文本
 */
void bot_recv(Bot *bot, int gid, int uid, const char *text) {
    Group *group = &bot->groups[gid];

    MsgBlock *tail_blk = NULL;
    ListNode *tail_node = list_back(&group->blocks);
    if (tail_node != NULL)
        tail_blk = LIST_ENTRY(tail_node, MsgBlock, group_node);
    if (tail_blk == NULL || tail_blk->tail == BLOCK_CAP) {
        MsgBlock *blk = (MsgBlock *)pool_alloc(bot->pool);
        if (blk == NULL) {
            ListNode *old_node = list_front(&bot->global_list);
            blk = LIST_ENTRY(old_node, MsgBlock, global_node);
            list_remove(&blk->global_node);
            list_remove(&blk->group_node);
            Group *old_group = &bot->groups[blk->group_id];
            old_group->msg_count -= (size_t)(blk->tail - blk->head);
            bot->evicted_blocks++;
        }
        blk->group_id = gid;
        blk->head = 0;
        blk->tail = 0;
        list_push_back(&group->blocks, &blk->group_node);
        list_push_back(&bot->global_list, &blk->global_node);
        tail_blk = blk;
    }

    Msg *m = &tail_blk->msgs[tail_blk->tail];
    m->uid = uid;
    strncpy(m->text, text, MSG_MAX_LEN - 1);
    m->text[MSG_MAX_LEN - 1] = '\0';
    tail_blk->tail++;
    group->msg_count++;
}

/**
 * 从群 gid 按时间从早到晚导出（并移除）至多 count 条最早的消息。
 *
 * 规则：
 * 1. 若群 gid 为空，输出一行 "EMPTY\n" 并返回；
 * 2. 依次从队头消息块输出 "[uid] text\n" 并推进 head、递减 msg_count；
 * 3. 每当一个块被读空，将其同时从群链表和 global_list 摘除，
 *    并调用 pool_free 归还给内存池。
 *
 * @param bot   Bot 指针
 * @param gid   群聊编号
 * @param count 至多导出的消息条数
 */
void bot_pop(Bot *bot, int gid, int count) {
    Group *group = &bot->groups[gid];

    if (group->msg_count == 0) {
        printf("EMPTY\n");
        return;
    }
    if (count <= 0) return;

    while (count > 0 && !list_empty(&group->blocks)) {
        ListNode *node = list_front(&group->blocks);
        MsgBlock *blk = LIST_ENTRY(node, MsgBlock, group_node);

        while (count > 0 && blk->head < blk->tail) {
            printf("[%d] %s\n",blk->msgs[blk->head].uid, blk->msgs[blk->head].text);
            blk->head++;
            group->msg_count--;
            count--;
        }
        if (blk->head == blk->tail) {
            list_remove(&blk->group_node);
            list_remove(&blk->global_node);
            pool_free(bot->pool, blk);
        }
    }
}

/**
 * 按时间从早到晚输出群 gid 当前缓存的全部消息。
 * 若群 gid 为空，输出一行 "EMPTY\n"。
 *
 * @param bot Bot 指针
 * @param gid 群聊编号
 */
void bot_show(const Bot *bot, int gid) {
    const Group *group = &bot->groups[gid];
    if (group->msg_count == 0) {
        printf("EMPTY\n");
        return;
    }

    for (ListNode *pos = group->blocks.next; pos != &group->blocks; pos = pos->next) {
        const MsgBlock *blk = LIST_ENTRY(pos, MsgBlock, group_node);
        for (int i = blk->head; i < blk->tail; i++) {
            printf("[%d] %s\n", blk->msgs[i].uid, blk->msgs[i].text);
        }
    }
}

/**
 * 清空群 gid 的所有消息块：将其全部从群链表和 global_list 摘除并归还内存池，
 * 同时将群 gid 的 msg_count 置 0。
 *
 * @param bot Bot 指针
 * @param gid 群聊编号
 */
void bot_clear(Bot *bot, int gid) {
    Group *group = &bot->groups[gid];
    while (!list_empty(&group->blocks)) {
        ListNode *old_node = list_front(&group->blocks);
        MsgBlock *blk = LIST_ENTRY(old_node, MsgBlock, group_node);
        list_remove(&blk->global_node);
        list_remove(&blk->group_node);
        pool_free(bot->pool, blk);
    }
    bot->groups[gid].msg_count = 0;
}

/**
 * 输出统计信息：
 * 第 1 行：blocks=<in_use>/<capacity> evicted=<evicted_blocks>
 * 第 2 行：群 0 到群 K-1 当前缓存的消息数，空格隔开
 *
 * @param bot Bot 指针
 */
void bot_stat(const Bot *bot) {
    printf("blocks=%zu/%zu evicted=%zu\n",
           pool_in_use(bot->pool),
           pool_capacity(bot->pool),
           bot->evicted_blocks);
    if (bot->num_groups > 0) {
        for (int i = 0; i < bot->num_groups; i++) {
            if (i > 0) {
                putchar(' ');
            }
            printf("%zu", bot->groups[i].msg_count);
        }
        putchar('\n');
    }
}

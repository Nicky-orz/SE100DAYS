#ifndef BOT_H
#define BOT_H

#include "list.h"
#include "pool.h"

#include <stddef.h>

/** 每个消息块固定最多存放的消息条数。 */
#define BLOCK_CAP 4

/** 每条消息文本的最大缓冲区长度（含结尾 '\0'）。 */
#define MSG_MAX_LEN 32

/**
 * 单条聊天消息。
 */
typedef struct Msg {
    int uid;
    char text[MSG_MAX_LEN];
} Msg;

/**
 * 固定大小的消息块（块状链表的节点）。
 *
 * 同一个 MsgBlock 会同时挂载在两条侵入式双向链表中：
 * 1. group_node  -> 所属群聊的 Group.blocks（按群内接收顺序）
 * 2. global_node -> Bot.global_list（按块的创建时间 FIFO）
 */
typedef struct MsgBlock {
    ListNode group_node;
    ListNode global_node;
    int group_id;
    int head;
    int tail;
    Msg msgs[BLOCK_CAP];
} MsgBlock;

/**
 * 单个群聊的消息缓存。
 */
typedef struct Group {
    ListNode blocks;  // 该群所有消息块（通过 MsgBlock.group_node 串联）
    size_t msg_count; // 该群当前缓存的消息总数
} Group;

/**
 * QQ Bot 多群聊天缓存管理器。
 */
typedef struct Bot {
    Pool *pool;            // 共享定长内存池（由外部创建与销毁）
    Group *groups;         // 动态分配的群聊数组（长度为 num_groups）
    int num_groups;        // 群聊总数 K
    ListNode global_list;  // 全局在用消息块链表（通过 MsgBlock.global_node 串联）
    size_t evicted_blocks; // 因内存池满累计淘汰的块数
} Bot;

void bot_init(Bot *bot, Pool *pool, int num_groups);

void bot_destroy(Bot *bot);

void bot_recv(Bot *bot, int gid, int uid, const char *text);

void bot_pop(Bot *bot, int gid, int count);

void bot_show(const Bot *bot, int gid);

void bot_clear(Bot *bot, int gid);

void bot_stat(const Bot *bot);

#endif // BOT_H

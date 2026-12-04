#include "bot.h"
#include "pool.h"

#include <stdio.h>
#include <string.h>

int main(void) {
    int num_groups;
    size_t max_blocks;
    int num_ops;
    if (scanf("%d %zu %d", &num_groups, &max_blocks, &num_ops) != 3) {
        return 0;
    }

    Pool pool;
    pool_init(&pool, sizeof(MsgBlock), max_blocks);

    Bot bot;
    bot_init(&bot, &pool, num_groups);

    char cmd[16];
    for (int i = 0; i < num_ops; i++) {
        if (scanf("%15s", cmd) != 1) {
            break;
        }
        if (strcmp(cmd, "RECV") == 0) {
            int gid, uid;
            char text[MSG_MAX_LEN];
            scanf("%d %d %31s", &gid, &uid, text);
            bot_recv(&bot, gid, uid, text);
        } else if (strcmp(cmd, "POP") == 0) {
            int gid, count;
            scanf("%d %d", &gid, &count);
            bot_pop(&bot, gid, count);
        } else if (strcmp(cmd, "SHOW") == 0) {
            int gid;
            scanf("%d", &gid);
            bot_show(&bot, gid);
        } else if (strcmp(cmd, "CLEAR") == 0) {
            int gid;
            scanf("%d", &gid);
            bot_clear(&bot, gid);
        } else if (strcmp(cmd, "STAT") == 0) {
            bot_stat(&bot);
        }
    }

    bot_destroy(&bot);
    bot_stat(&bot);
    pool_destroy(&pool);
    return 0;
}

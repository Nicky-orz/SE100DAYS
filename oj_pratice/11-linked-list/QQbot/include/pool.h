#ifndef POOL_H
#define POOL_H

#include "list.h"

#include <stddef.h>

/**
 * 固定容量定长内存池。
 *
 * 初始化时一次性申请一整块连续内存，并将所有空闲槽位通过 free_list 串联起来。
 */
typedef struct Pool {
    void *buffer;       // 一次性申请的连续内存首地址
    ListNode free_list; // 空闲槽位链表（复用 list.h）
    size_t slot_size;   // 每个槽位的实际字节数（向上对齐且 >= sizeof(ListNode)）
    size_t capacity;    // 内存池总槽位数
    size_t in_use;      // 当前已分配的槽位数
} Pool;

void pool_init(Pool *pool, size_t obj_size, size_t capacity);

void pool_destroy(Pool *pool);

void *pool_alloc(Pool *pool);

void pool_free(Pool *pool, void *ptr);

size_t pool_in_use(const Pool *pool);

size_t pool_capacity(const Pool *pool);

#endif // POOL_H

#include "pool.h"

#include <stddef.h>
#include <stdlib.h>

/**
 * 初始化定长内存池。
 *
 * 一次性申请 capacity * slot_size 字节的连续内存，并将所有槽位依次挂入 free_list。
 *
 * @param pool     内存池指针
 * @param obj_size 单个对象的字节数
 * @param capacity 内存池最大槽位数
 */
void pool_init(Pool *pool, size_t obj_size, size_t capacity) {
    size_t align = _Alignof(max_align_t);
    if (obj_size < sizeof(ListNode)) {
        obj_size = sizeof(ListNode);
    }
    pool->slot_size = (obj_size + align - 1) / align * align;
    pool->capacity = capacity;
    pool->in_use = 0;
    list_init(&pool->free_list);

    pool->buffer = malloc(capacity * pool->slot_size);
    char *base = (char *)pool->buffer;
    for (size_t i = 0; i < capacity; i++) {
        ListNode *node = (ListNode *)(base + i * pool->slot_size);
        list_push_back(&pool->free_list, node);
    }
}

/**
 * 销毁内存池，释放底层连续内存并重置状态。
 *
 * @param pool 内存池指针
 */
void pool_destroy(Pool *pool) {
    free(pool->buffer);
    pool->buffer = NULL;
    list_init(&pool->free_list);
    pool->slot_size = 0;
    pool->capacity = 0;
    pool->in_use = 0;
}

/**
 * 从内存池中分配一个槽位。
 *
 * 若 free_list 为空，返回 NULL；否则取出链表头节点、将其从 free_list 摘除、
 * 递增 in_use 并返回该槽位指针。
 *
 * @param pool 内存池指针
 * @return 成功返回槽位指针，池满返回 NULL
 */
void *pool_alloc(Pool *pool) {
    if (list_empty(&pool->free_list)) return NULL;
    ListNode *head = list_front(&pool->free_list);
    list_remove(head);
    pool->in_use++;
    return head;
}

/**
 * 将之前分配的槽位归还给内存池。
 *
 * 若 ptr 为 NULL 则直接返回；否则将 ptr 强转为 ListNode * 挂回 free_list，
 * 并递减 in_use。
 *
 * @param pool 内存池指针
 * @param ptr  待归还的槽位指针
 */
void pool_free(Pool *pool, void *ptr) {
    if (!ptr) return;
    ptr = (ListNode *) ptr;
    list_push_back(&pool->free_list, ptr);
    pool->in_use--;
}

/**
 * 返回当前已分配的槽位数。
 */
size_t pool_in_use(const Pool *pool) {
    return pool->in_use;
}

/**
 * 返回内存池总容量。
 */
size_t pool_capacity(const Pool *pool) {
    return pool->capacity;
}

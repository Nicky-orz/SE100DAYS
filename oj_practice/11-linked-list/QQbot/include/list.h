#ifndef LIST_H
#define LIST_H

#include <stdbool.h>
#include <stddef.h>

/**
 * 侵入式双向循环链表节点（带哨兵头节点）。
 *
 * 将 ListNode 作为成员嵌入到业务结构体中，即可使同一个结构体实例
 * 同时挂载在多条不同的双向链表上。
 */
typedef struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
} ListNode;

/**
 * 通过结构体成员指针 ptr，反推出包含该成员的宿主结构体指针。
 *
 * @param ptr    指向 ListNode 成员的指针
 * @param type   宿主结构体类型名
 * @param member ListNode 在宿主结构体中的成员名
 */
#define LIST_ENTRY(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

void list_init(ListNode *head);

bool list_empty(const ListNode *head);

void list_push_front(ListNode *head, ListNode *node);

void list_push_back(ListNode *head, ListNode *node);

void list_remove(ListNode *node);

ListNode *list_front(const ListNode *head);

ListNode *list_back(const ListNode *head);

#endif // LIST_H

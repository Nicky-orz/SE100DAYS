#include "list.h"

/**
 * 初始化哨兵头节点，使其 prev 和 next 均指向自身。
 *
 * @param head 哨兵头节点指针
 */
void list_init(ListNode *head) {
    head->prev = head;
    head->next = head;
}

/**
 * 判断链表是否为空。
 *
 * @param head 哨兵头节点指针
 * @return 若链表为空返回 true，否则返回 false
 */
bool list_empty(const ListNode *head) {
    return head->next == head;
}

/**
 * 将 node 插入到链表头部（哨兵 head 之后）。
 *
 * @param head 哨兵头节点指针
 * @param node 待插入节点指针
 */
void list_push_front(ListNode *head, ListNode *node) {
    ListNode *first = head->next;
    node->prev = head;
    node->next = first;
    head->next = node;
    first->prev = node;
}

/**
 * 将 node 插入到链表尾部（哨兵 head 之前）。
 *
 * @param head 哨兵头节点指针
 * @param node 待插入节点指针
 */
void list_push_back(ListNode *head, ListNode *node) {
    ListNode *last = head->prev;
    node->next = head;
    node->prev = last;
    head->prev = node;
    last->next = node; 
}

/**
 * 将 node 从当前所在的双向链表中摘除，并将其 prev / next 置为 NULL。
 *
 * @param node 待摘除节点指针
 */
void list_remove(ListNode *node) {
    ListNode *pre = node->prev, *nxt = node->next;
    pre->next = nxt;
    nxt->prev = pre;
    node->next = node->prev = NULL;
}

/**
 * 获取链表的第一个有效节点。
 *
 * @param head 哨兵头节点指针
 * @return 若链表非空返回第一个节点指针，否则返回 NULL
 */
ListNode *list_front(const ListNode *head) {
    return list_empty(head) ? NULL : head->next;
}

/**
 * 获取链表的最后一个有效节点。
 *
 * @param head 哨兵头节点指针
 * @return 若链表非空返回最后一个节点指针，否则返回 NULL
 */
ListNode *list_back(const ListNode *head) {
    return list_empty(head) ? NULL : head->prev;
}

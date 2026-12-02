#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int val;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} Set;

Node *new_node(int val, Node *next);
void set_print(const Set *s);
void set_free(Set *s);

void set_insert(Set *s, int val);
Set set_intersect(const Set *a, const Set *b);
Set set_union(const Set *a, const Set *b);

int main(void) {
    int n;
    scanf("%d", &n);
    Set a = {NULL};
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        set_insert(&a, x);
    }

    int m;
    scanf("%d", &m);
    Set b = {NULL};
    for (int i = 0; i < m; i++) {
        int x;
        scanf("%d", &x);
        set_insert(&b, x);
    }

    Set inter = set_intersect(&a, &b);
    Set uni = set_union(&a, &b);

    set_print(&a);
    set_print(&b);
    set_print(&inter);
    set_print(&uni);

    set_free(&a);
    set_free(&b);
    set_free(&inter);
    set_free(&uni);
    return 0;
}

Node *new_node(int val, Node *next) {
    Node *node = malloc(sizeof(Node));
    node->val = val;
    node->next = next;
    return node;
}

void set_print(const Set *s) {
    if (s->head == NULL) {
        printf("empty\n");
        return;
    }
    for (const Node *cur = s->head; cur != NULL; cur = cur->next) {
        printf("%d ", cur->val);
    }
    printf("\n");
}

void set_free(Set *s) {
    Node *cur = s->head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    s->head = NULL;
}

/* === 请仅修改以下三个函数的实现 === */

void set_insert(Set *s, int val) {
    // TODO: 将整数 val 插入集合 s，保持链表严格升序；若 val 已在集合中，则不重复插入
   if (s->head == NULL || s->head->val > val) {
        s->head = new_node(val, s->head);
        return;
    }
    Node *tail = s->head;
    while (tail->next != NULL && tail->next->val < val) {
        tail = tail->next;
    }
    if (tail->val == val) return;
    if (tail->next != NULL && tail->next->val == val) return;
    tail->next = new_node(val, tail->next);
    return;
}

Set set_intersect(const Set *a, const Set *b) {
    Node *newroot = NULL;
    Node *newtail = NULL;
    Node *A = a->head;
    Node *B = b->head;
    while (A != NULL && B != NULL) {
        while (A != NULL && B != NULL && A->val < B->val)
            A = A->next;
        if (A != NULL && B != NULL && A->val == B->val) {
            if (newtail == NULL)
                newroot = new_node(A->val, NULL), newtail = newroot;
            else {
                newtail->next = new_node(A->val, NULL);
                newtail = newtail->next;
            }
        } 
        if (B != NULL) B = B->next;
    }
    return (Set){newroot};
}

Set set_union(const Set *a, const Set *b) {
    Node *newroot = NULL;
    Node *newtail = NULL;
    Node *A = a->head;
    Node *B = b->head;
    while (A != NULL && B != NULL) {
        if (A->val > B->val) {
            if (newtail == NULL) {
                newroot = newtail = new_node(B->val, NULL);
                B = B->next;
            }
            else {
                newtail->next = new_node(B->val, newtail->next);
                newtail = newtail->next;
                B = B->next;
            }
        }
        else {
            if (A->val == B->val) B = B->next;
            if (newtail == NULL) {
                newroot = newtail = new_node(A->val, NULL);
                A = A->next;
            }
            else {
                newtail->next = new_node(A->val, newtail->next);
                newtail = newtail->next;
                A = A->next;
            }
        }
    }
    while (A != NULL) {
        if (newtail == NULL) {
            newroot = newtail = new_node(A->val, NULL);
            A = A->next;
        }
        else {
            newtail->next = new_node(A->val, newtail->next);
            newtail = newtail->next;
            A = A->next;
        }
    }
    while (B != NULL) {
        if (newtail == NULL) {
            newroot = newtail = new_node(B->val, NULL);
            B = B->next;
        }
        else {
            newtail->next = new_node(B->val, newtail->next);
            newtail = newtail->next;
            B = B->next;
        }
    }
    return (Set){newroot};
}

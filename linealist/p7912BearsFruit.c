#include <stdio.h>
#include <stdlib.h>
typedef struct Node{
    int val;
    int id;
    struct Node *pre, *nxt;
}Node;
typedef struct List{
    Node *head;
    Node *tail;
}List;

typedef struct Nod{
    Node *n;
    struct Nod *pre, *nxt;
}Nod;
typedef struct Lis{
    Nod *head;
    Nod *tail;
}Lis;
List l1;
Lis l2;
int n;

void ini(List *l) {
    l->head = malloc(sizeof(Node));
    l->tail = malloc(sizeof(Node));
    l->head->val = l->tail->val = -1;
    l->head->nxt = l->tail;
    l->tail->pre = l->head;
}

void ins(List *l, int val, int id) {
    Node *newnode = malloc(sizeof(Node));
    newnode->val = val;
    newnode->id = id;
    newnode->pre = l->tail->pre;
    newnode->nxt = l->tail;
    l->tail->pre->nxt = newnode;
    l->tail->pre = newnode;
}

void del(List *l, Node *x) {
    x->pre->nxt = x->nxt;
    x->nxt->pre = x->pre;
    free(x);
}

void init(Lis *l) {
    l->head = malloc(sizeof(Nod));
    l->tail = malloc(sizeof(Nod));
    l->head->nxt = l->tail;
    l->tail->pre = l->head;
}

void inse(Lis *l, Node *x) {
    Nod *newnode = malloc(sizeof(Nod));
    newnode->n = x;
    newnode->pre = l->tail->pre;
    newnode->nxt = l->tail;
    l->tail->pre->nxt = newnode;
    l->tail->pre = newnode;
}

void dele(Lis *l, Nod *x) {
    x->pre->nxt = x->nxt;
    x->nxt->pre = x->pre;
    free(x);
}

int main() {
    ini(&l1); init(&l2);
    scanf("%d", &n);
    int t, lt = -1;
    for (int i = 1; i <= n; i++) {
        scanf("%d", &t);
        ins(&l1, t, i);
        if (t != lt)
            inse(&l2, l1.tail->pre);
        lt = t;
    }

    while (l1.head->nxt != l1.tail && l2.head->nxt != l2.tail) {
        Nod *cur = l2.head->nxt;
        while (cur != l2.tail) {
            Nod *t1 = cur->nxt;
            Node *headnode = cur->n;
            Node *t2 = headnode->nxt;
            if (headnode == l1.tail) break;
            if (t2->val != headnode->val) {
                printf("%d ", headnode->id);
                del(&l1, headnode);
                dele(&l2, cur);
            }
            else {
                printf("%d ", headnode->id);
                cur->n = t2;
                del(&l1, headnode);
                if (cur->pre != l2.head && cur->pre->n->val == cur->n->val)
                    dele(&l2, cur);
            }
            cur = t1;
        }

        printf("\n");
    }
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define maxp 105
typedef struct Node{
    int val;
    struct Node *nxt;
}Node;
typedef struct List{
    Node *head, *tail;
}List;

int maxd;
int total_size;
List h[maxp];

void init(List *l) {
    l->head = malloc(sizeof(Node));
    l->head->val = -1;
    l->head->nxt = l->tail;
    l->tail = l->head;
}

void ins(List *l, int val) {
    Node *newnode = malloc(sizeof(Node));
    newnode->val = val;
    newnode->nxt = NULL;
    l->tail->nxt = newnode;
    l->tail = newnode;
}

void del(List *l) {
    Node *x = l->head->nxt;
    if (x != NULL) {
        l->head->nxt = x->nxt;
        if (x->nxt == NULL) l->tail = l->head;
        free(x);
    }
}

int max (int a, int b) {
    return a > b ? a : b;
}
int main() {
    for (int i = 0; i <= 100; i++)
        init(&h[i]);
    char buf[10];
    while (scanf("%s", buf) != EOF) {
        if (strcmp(buf, "push") == 0) {
            int id, p;
            scanf("%d %d", &id, &p);
            ins(&h[p], id);
            maxd = max(maxd, p);
            total_size++;
        }
        if (strcmp(buf, "pop") == 0) {
            if (total_size == 0) continue;
            del(&h[maxd]);
            total_size--;
            while (maxd >= 0 && h[maxd].head->nxt == NULL)
                maxd--;
        }
        if (strcmp(buf, "is_empty") == 0) {
            printf(total_size ? "false\n" : "true\n");
        }
        if (strcmp(buf, "size") == 0) {
            printf("%d\n", total_size);
        }
        if (strcmp(buf, "cut") == 0) {
            int p;
            scanf("%d", &p);
            if (p > 100) p = 101;
            for (int i = p - 1; i >= 0; i--) {
                while (h[i].head->nxt != NULL)
                    del(&h[i]), total_size--;
            }
            while (maxd >= 0 && h[maxd].head->nxt == NULL)
                maxd--;
        }
        if (strcmp(buf, "print") == 0) {
            int p = maxd;
            int x;
            Node *cur = h[p].head->nxt;
            scanf("%d", &x);
            x--;
            while (p >= 0 && x--) {
                if (cur->nxt != NULL)
                    cur = cur->nxt;
                else {
                    cur = h[--p].head->nxt;
                    while (cur == NULL)
                        cur = h[--p].head->nxt;
                }
            }
            printf("%d\n", cur->val);
        }
    }
    return 0;
}
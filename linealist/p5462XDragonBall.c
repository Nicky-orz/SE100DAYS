#include <stdio.h>
#include <stdlib.h>
#define maxn 100005
typedef struct Node{
    int val;
    struct Node *pre, *nxt;
}Node;

typedef struct List{
    Node *head;
    Node *tail;
}List;
Node *pos[maxn];

void initiate(List *l) {
    l->head = malloc(sizeof(Node));
    l->tail = malloc(sizeof(Node));
    l->head->nxt = l->tail;
    l->head->pre = NULL;
    l->tail->pre = l->head;
    l->tail->nxt = NULL;
}

void insert(List *l, int val) {
    pos[val] = malloc(sizeof(Node));
    Node *newnode = pos[val];
    newnode->val = val;
    newnode->nxt = l->tail;
    newnode->pre = l->tail->pre;
    l->tail->pre->nxt = newnode;
    l->tail->pre = newnode;
}

void delete(Node *x) {
    x->nxt->pre = x->pre;
    x->pre->nxt = x->nxt;
    free(x);
}


void print(List *l) {
    Node *cur = l->head->nxt;
    while (cur != l->tail) {
        printf("%d ", cur->val);
        cur = cur->nxt;
    }
}
int main() {
    int n, maxd = -maxn;
    scanf("%d", &n);
    List a;
    initiate(&a);
    for (int i = 0; i < n; i++) {
        int val;
        scanf("%d", &val);
        insert(&a, val);
        maxd = maxd > val ? maxd : val;
    }
    for (int i = maxd; i >= 0; i--) {
        if (pos[i] != NULL) {
            if (pos[i]->nxt != a.tail) {
                int val1 = pos[i]->val, val2 = pos[i]->nxt->val;
                printf("%d %d ", val1, val2);
                delete(pos[i]->nxt);
                delete(pos[i]);                
                pos[val2] = NULL;
                pos[val1] = NULL;
            }
            else {
                for (int j = i - 1; j >= 0; j--)
                    if (pos[j] != NULL) {
                        int val1 = pos[j]->val, val2 = pos[j]->nxt->val;
                        printf("%d %d ", val1, val2);
                        delete(pos[j]->nxt);
                        delete(pos[j]);                
                        pos[val2] = NULL;
                        pos[val1] = NULL;
                        break;
                    }
            }
        }
    }
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
int n;
typedef struct node{
    int val;
    int wei;
    int sum;
    struct node *pre;
    struct node *nxt;
}node;
typedef struct list{
    node *head;
    node *tail;
    node *p;
}list;
list l;
int ans[1000005];

void upd(node *x) {
    x->wei = x->pre->wei + 1;
    x->sum = x->pre->sum + x->val;
    ans[x->wei] = ans[x->wei - 1] > x->sum ? ans[x->wei - 1] : x->sum;
}

void ini() {
    l.head = malloc(sizeof(node));
    l.tail = malloc(sizeof(node));
    l.head->pre = NULL;
    l.head->nxt = l.tail;
    l.tail->nxt = NULL;
    l.tail->pre = l.head;
    l.p = l.tail;
    l.head->wei = 0;
    l.head->sum = 0;
    l.tail->wei = 1;
    l.tail->sum = 0;
    ans[0] = INT_MIN;
}

void ins(int x) {
    node *new = malloc(sizeof(node));
    new->val = x;
    new->nxt = l.p;
    new->pre = l.p->pre;
    l.p->pre->nxt = new;
    l.p->pre = new;
    upd(new);
    upd(l.p);
}

void del() {
    node *delp = l.p->pre;
    if (delp == l.head) return;
    delp->pre->nxt = delp->nxt;
    delp->nxt->pre = delp->pre;
    free(delp);
    upd(l.p);
}

void lef() {
    if (l.p->pre != l.head)
        l.p = l.p->pre;
}
void rig() {
    if (l.p != l.tail) {
        l.p = l.p->nxt;
        upd(l.p);
    }
}

int qry(int k) {
    return ans[k];
}

int main() {
    ini();
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        char ord;
        scanf(" %c", &ord);
        if (ord == 'I') {
            int x;
            scanf("%d", &x);
            ins(x);
        }
        if (ord == 'D') del();
        if (ord == 'L') lef();
        if (ord == 'R') rig();
        if (ord == 'Q') {
            int k;
            scanf("%d", &k);
            printf("%d\n", qry(k));
        }
    }
    return 0;
}
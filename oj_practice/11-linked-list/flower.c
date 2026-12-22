#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define maxn 2005

typedef struct node {
    int hp;
    int atk;
}node;

typedef struct LNode {
    int val;
    struct LNode *next;
}LNode;

typedef struct list {
    LNode *head;
    LNode *tail;
    int size;
}list;

int n, m, q;
node f[maxn];
list a[maxn];
long long ans;

void push(list *v, int x) {
    LNode *p = malloc(sizeof(LNode));
    p->val = x;
    p->next = NULL;
    if (v->tail != NULL) v->tail->next = p;
    else v->head = p;
    v->tail = p;
    v->size++;
}

void print(list *v) {
    printf("%d ", v->size);
    for (LNode *p = v->head; p != NULL; p = p->next)
            printf("%d ", p->val);
    printf("\n");
}

void move(int s, int x, int y, int t) {
    LNode *prev = NULL;
    LNode *l = a[s].head;
    while (l && l->val != x) {
        prev = l;
        l = l->next;
    }
    LNode *r = l;
    int moved = 1;
    while (r && r->val != y) 
        r = r->next, moved++;
    LNode *sta = l;
    LNode *after = r->next;
    if (prev) prev->next = after;
    else a[s].head = after;
    if (a[s].tail == r) a[s].tail = prev;
    r->next = NULL;
    if (a[t].tail) a[t].tail->next = sta;
    else a[t].head = sta;
    a[t].tail = r;
    a[t].size += moved;
    a[s].size -= moved;
}

void reverse(int s) {
    LNode *cur = a[s].head;
    if (cur == NULL) return;
    LNode *p = cur;
    LNode *pre = NULL;
    while (cur != NULL) {
        LNode *nxt = cur->next;
        cur->next = pre;
        pre = cur;
        cur = nxt;
    }
    a[s].head = pre;
    a[s].tail = p;
    a[s].tail->next = NULL;
}

void drain(int s, int d) {
    LNode *pre = NULL;
    LNode *p = a[s].head;
    while (p) {
        LNode *nxt = p->next;
        f[p->val].hp -= d;
        if (f[p->val].hp <= 0) {
            ans += f[p->val].atk;
            if (pre == NULL) a[s].head = nxt;
            else pre->next = nxt;
            if (p == a[s].tail) a[s].tail = pre;
            a[s].size--;
            free(p);
        } else pre = p;
        p = nxt;
    }
    if (a[s].head == NULL) a[s].tail = NULL;
}

int main() {
    scanf("%d%d%d", &n, &m, &q);
    for (int i = 1; i <= n; i++)
        scanf("%d%d", &f[i].hp, &f[i].atk);

    for (int i = 1; i <= m; i++) {
        int t;
        scanf("%d", &t);
        for (int j = 1; j <= t; j++) {
            int tt;
            scanf("%d", &tt);
            push(&a[i], tt);
        }
    }

    for (int i = 1; i <= q; i++) {
        char ord[10] = {};
        scanf("%s", ord);
        if (strcmp(ord, "MOVE") == 0) {
            int s, x, y, t;
            scanf("%d%d%d%d", &s, &x, &y, &t);
            move(s, x, y, t);
        }
        if (strcmp(ord, "REVERSE") == 0) {
            int s;
            scanf("%d", &s);
            reverse(s);
        }
        if (strcmp(ord, "DRAIN") == 0) {
            int s, d;
            scanf("%d%d", &s, &d);
            drain(s, d);
        }
    }

    printf("%lld\n", ans);
    for (int i = 1; i <= m; i++)
        print(&a[i]);
    return 0;
}
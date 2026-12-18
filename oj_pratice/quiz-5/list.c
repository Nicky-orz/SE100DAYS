#include <stdio.h>
#include <stdlib.h>
#define maxn 200005
typedef struct Node
{
    int val;
    struct Node *pre, *nxt;
} Node;

typedef struct List
{
    Node *head;
    Node *tail;
} List;

int n;
Node *pos[maxn];

void init(List *l)
{
    l->head = malloc(sizeof(Node));
    l->tail = malloc(sizeof(Node));
    l->head->val = 0;
    l->head->pre = NULL;
    l->head->nxt = l->tail;
    l->tail->pre = l->head;
    l->tail->nxt = NULL;
    pos[0] = l->head;
}

List l;
void print()
{
    Node *cur = l.head->nxt;
    if (cur == l.tail)
        printf("EMPTY\n");
    while (cur != l.tail)
    {
        printf("%d ", cur->val);
        cur = cur->nxt;
    }
    printf("\n");
}

void ins_tail(List *l, int val)
{
    Node *newnode = malloc(sizeof(Node));
    pos[val] = newnode;
    newnode->val = val;
    newnode->nxt = l->tail;
    newnode->pre = l->tail->pre;
    l->tail->pre->nxt = newnode;
    l->tail->pre = newnode;
}

void ins(List *l, int x, int y)
{
    Node *nodex = pos[x];
    Node *newnode = malloc(sizeof(Node));
    pos[y] = newnode;
    newnode->val = y;
    newnode->pre = nodex;
    newnode->nxt = nodex->nxt;
    nodex->nxt->pre = newnode;
    nodex->nxt = newnode;
}

void del(Node *x)
{
    pos[x->val] = NULL;
    x->nxt->pre = x->pre;
    x->pre->nxt = x->nxt;
    free(x);
}

void move(int l, int r, int x)
{
    Node *nl = pos[l];
    Node *nr = pos[r];
    Node *nx = pos[x];
    nl->pre->nxt = nr->nxt;
    nr->nxt->pre = nl->pre;
    nl->pre = nx;
    nr->nxt = nx->nxt;
    nx->nxt->pre = nr;
    nx->nxt = nl;
}

void del_range(List *L, int l, int r)
{
    Node *nr = pos[r];
    Node *cur = pos[l];
    while (cur != L->tail && cur != nr)
    {
        cur = cur->nxt;
        pos[cur->pre->val] = NULL;
        del(cur->pre);
    }
    pos[r] = NULL;
    del(nr);
}

void swap(int l, int r, int a, int b)
{
    Node *lpre = pos[l]->pre;
    Node *apre = pos[a]->pre;
    if (apre == pos[r])
    {
        move(l, r, b);
        return;
    }
    if (lpre == pos[b])
    {
        move(a, b, r);
        return;
    }
    move(l, r, apre->val);
    move(a, b, lpre->val);
}

void reverse(List *l, int k)
{
    Node *cur = l->head->nxt;
    Node *tal = cur;
    int cnt;
    while (cur != l->tail)
    {
        tal = cur;
        cnt = 0;
        for (int i = 0; i < k - 1 && tal != l->tail; i++)
            tal = tal->nxt, cnt++;
        if (tal == l->tail) break;
        Node *bef = cur->pre;
        Node *aft = tal->nxt;

        Node *p = cur;
        while (p != aft)
        {
            Node *t = p->nxt;
            p->nxt = p->pre;
            p->pre = t;
            p = t;
        }

        bef->nxt = tal;
        tal->pre = bef;
        aft->pre = cur;
        cur->nxt = aft;
        
        cur = aft;
        //print();
    }
}

int main()
{
    scanf("%d", &n);
    init(&l);
    for (int i = 1; i <= n; i++)
        ins_tail(&l, i);
    int q;
    scanf("%d", &q);
    while (q--)
    {
        char ord;
        scanf(" %c", &ord);
        if (ord == 'I')
        {
            int x, y;
            scanf("%d %d", &x, &y);
            ins(&l, x, y);
        }
        else if (ord == 'D')
        {
            int x;
            scanf("%d", &x);
            del(pos[x]);
        }
        else if (ord == 'M')
        {
            int L, r, x;
            scanf("%d %d %d", &L, &r, &x);
            move(L, r, x);
        }
        else if (ord == 'E')
        {
            int L, R;
            scanf("%d %d", &L, &R);
            del_range(&l, L, R);
        }
        else if (ord == 'S')
        {
            int L, R, A, B;
            scanf("%d %d %d %d", &L, &R, &A, &B);
            swap(L, R, A, B);
        }
        else if (ord == 'R')
        {
            int k;
            scanf("%d", &k);
            reverse(&l, k);
        }
        //print();
    }
    print();
    return 0;
}

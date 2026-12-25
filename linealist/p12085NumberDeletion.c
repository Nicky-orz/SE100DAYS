#include <stdio.h>
#include <stdlib.h>

#define maxn    500005
#define maxh 2000005

typedef struct Node{
    long long val;
    int idx;
    int deleted;
    struct Node *pre, *nxt;
}Node;
typedef struct List{
    Node *head;
    Node *tail;
}List;

typedef struct HeapItem{
    long long val;
    int idx;
}HeapItem;
HeapItem heap[maxh];
int heapSize = 0;

int cmp(HeapItem a, HeapItem b){
    if(a.val != b.val) return a.val < b.val;
    return a.idx < b.idx;
}
void up(int x){
    while(x > 1 && cmp(heap[x], heap[x/2])){
        HeapItem t = heap[x];
        heap[x] = heap[x/2];
        heap[x/2] = t;
        x /= 2;
    }
}
void down(int x) {
    while (x * 2 <= heapSize){
        int t = x * 2;
        if (t + 1 <= heapSize && cmp(heap[t+1], heap[t])) t++;
        if (!cmp(heap[t], heap[x])) break;
        HeapItem tmp = heap[x];
        heap[x] = heap[t];
        heap[t] = tmp;
        x = t;
    }
}
void heapPush(HeapItem it) {
    heap[++heapSize] = it;
    up(heapSize);
}
HeapItem heapTop() {
    return heap[1];
}
void heapPop(void) {
    if(heapSize == 0) return;
    heap[1] = heap[heapSize--];
    if(heapSize > 0) down(1);
}

List l;
Node *pos[maxn];

void init(List *l){
    l->head = malloc(sizeof(Node));
    l->tail = malloc(sizeof(Node));
    l->head->val = l->tail->val = -1;
    l->head->idx = l->tail->idx = 0;
    l->head->deleted = l->tail->deleted = 1;
    l->head->nxt = l->tail;
    l->tail->pre = l->head;
}

Node *ins(List *l, long long val, int idx){
    Node *newnode = malloc(sizeof(Node));
    newnode->val = val;
    newnode->idx = idx;
    newnode->deleted = 0;
    newnode->nxt = l->tail;
    newnode->pre = l->tail->pre;
    l->tail->pre->nxt = newnode;
    l->tail->pre = newnode;
    return newnode;
}

void del(Node *x){
    x->pre->nxt = x->nxt;
    x->nxt->pre = x->pre;
    x->deleted = 1;
}

int main(){
    int n, k;
    scanf("%d %d", &n, &k);
    init(&l);

    for(int i = 1; i <= n; i++){
        long long v; scanf("%lld", &v);
        Node *nd = ins(&l, v, i);
        pos[i] = nd;
        HeapItem it = {v, i};
        heapPush(it);
    }

    for(int step = 0; step < k; step++){
        HeapItem top;
        while (1) {
            top = heapTop();
            Node *nd = pos[top.idx];
            if(!nd->deleted && nd->val == top.val) break;
            heapPop();
        }
        heapPop();
        Node *nd = pos[top.idx];
        Node *L = nd->pre;
        Node *R = nd->nxt;
        if(!L->deleted){
            L->val += top.val;
            HeapItem it = {L->val, L->idx};
            heapPush(it);
        }
        if(!R->deleted){
            R->val += top.val;
            HeapItem it = {R->val, R->idx};
            heapPush(it);
        }
        del(nd);
    }
    int first = 1;
    for(Node *p = l.head->nxt; p != l.tail; p = p->nxt){
        if(!first) printf(" ");
        printf("%lld", p->val);
        first = 0;
    }
    printf("\n");
    return 0;
}
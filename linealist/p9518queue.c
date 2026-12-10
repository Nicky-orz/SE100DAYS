#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int n;
typedef struct node{
    char name[12];
    struct node* nxt;
}node;
typedef struct list{
    node *head;
    node *tail;
}list;

list l;
int de;
char l1[12], l2[12];

void ini(list *l) {
    l->head = malloc(sizeof(node));
    l->head->nxt = NULL;
    memset(l->head->name, 0, sizeof(l->head->name));
    l->tail = l->head;
} 

void ins(list *l, char *name) {
    node *newnode = malloc(sizeof(node));
    memset(newnode, 0, sizeof(node));
    strcpy(newnode->name, name);
    newnode->nxt = NULL;
    l->tail->nxt = newnode;
    l->tail = newnode;
}

void del(list *l, char *name) {
    node *pre = l->head;
    node *cur = l->head->nxt;
    while (cur != NULL && strcmp(cur->name, name) != 0) {
        pre = cur;
        cur = cur->nxt;
    } 
    if (cur == NULL) return;
    if (cur == l->tail) l->tail = pre;
    pre->nxt = cur->nxt;
    free(cur);
}

int start(list *l) {
    if (de == 1) {del(l, l1); ins(l, l1);}
    else if (de == 2) {del(l, l1); del(l, l2); ins(l, l1); ins(l, l2);}
    de = 0;
    if (l->head == l->tail) return 1;
    node cur1 = *(l->head->nxt);
    printf("%s ", cur1.name);
    de++; strcpy(l1, cur1.name);
    if (l->head->nxt != l->tail) {
        node cur2 = *(l->head->nxt->nxt);
        printf("%s ", cur2.name);
        de++; strcpy(l2, cur2.name);
    }
    printf("\n");
    return 0;
}

int arrive(list *l, char *name) {
    node *cur = l->head->nxt;
    while (cur != NULL && strcmp(cur->name, name) != 0)
        cur = cur->nxt;
    if (cur != NULL) return 1;
    ins(l, name);
    return 0;
}

int leave(list *l, char *name) {
    node *cur = l->head->nxt;
    while (cur != NULL && strcmp(cur->name, name) != 0)
        cur = cur->nxt;
    if (cur == NULL) return 1;
    if (de >= 1 && strcmp(l1, name) == 0) return 1;
    if (de == 2 && strcmp(l2, name) == 0) return 1;
    del(l, name);
    return 0;
}
int main() {
    ini(&l);
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        char ord[10] = {};
        scanf("%s", ord);
        if (strcmp(ord, "start") == 0) if (start(&l)) printf("Error\n");
        if (strcmp(ord, "arrive") == 0) {
            char *name = malloc(12 * sizeof(char));
            scanf("%s", name);
            if(!arrive(&l, name)) printf("OK\n");
            else printf("Error\n");
            free(name);
        }
        if (strcmp(ord, "leave") == 0) {
            char *name = malloc(12 * sizeof(char));
            scanf("%s", name);
            if (!leave(&l, name)) printf("OK\n");
            else printf("Error\n");
            free(name);
        }
    }
    return 0;
}
//C语言没有STL用，O(n**2)会有TLE，不改了，本来就是练练链表基本操作的
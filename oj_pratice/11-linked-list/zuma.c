#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node{
    char col;
    struct node *pre, *nxt;
}node;

node *head, *tail;
int len;
int main() {
    char ori[10005] = {};
    scanf("%s", ori);
    len = strlen(ori);
    for (int i = 0; i < strlen(ori); i++) {
        if (head == NULL && tail == NULL) {
            head = tail = malloc(sizeof(node));
            head->col = ori[0];
            head->nxt = tail->pre = NULL;
        }
        else {
            tail->nxt = malloc(sizeof(node));
            *(tail->nxt) = (node){ori[i], tail, NULL};
            tail = tail->nxt;
        }
    }
    int t;
    scanf("%d", &t);
    while (t--) {
        int x;
        char c;
        scanf("%d %c", &x, &c);           
        node *cur;
        if (x < len/2) {
            cur = head;
            int pos = 0;
            while (pos < x) {
                pos++;
                cur = cur->nxt;
            }
        }
        else {
            cur = tail;
            int pos = len - 1;
            while (pos > x) {
                pos--;
                cur = cur->pre;
            }
        }
        int dec = 0;
        node *lef, *rig;
        if (len == 0) {
            node *newnode = malloc(sizeof(node));
            newnode->col = c;
            newnode->nxt = newnode->pre = NULL;
            head = tail = newnode;
            len++;
            continue;
        }
        else if (x == len) lef = tail, rig = NULL, cur = NULL;
        else lef = cur->pre, rig = cur;
        while (lef != NULL && lef->col == c)
            lef = lef->pre, dec++;
        while (rig != NULL && rig->col == c)
            rig = rig->nxt, dec++;
        if (lef == NULL) lef = head;
        if (rig == NULL) rig = tail;
        if (lef->col != c) lef = lef->nxt;
        if (rig->col != c) rig = rig->pre;
        if (dec >= 2) {
            while (lef != rig) {
                node *del = lef;
                if (lef->pre != NULL)
                    lef->pre->nxt = lef->nxt;
                else
                    head = lef->nxt;
                if (lef->nxt != NULL)
                    lef->nxt->pre = lef->pre;
                else
                    tail = lef->pre;
                lef = lef->nxt;
                free(del);
            }
            if (lef->pre != NULL)
                lef->pre->nxt = lef->nxt;
            else
                head = lef->nxt;
            if (lef->nxt != NULL)
                lef->nxt->pre = lef->pre;
            else
                tail = lef->pre;
            free(lef);
            len -= dec;
        }
        else {
            node *newnode = malloc(sizeof(node));
            newnode->col = c;
            if (cur == head) {
                newnode->nxt = head;
                newnode->pre = NULL;
                head->pre = newnode;
                head = newnode;
            }
            else if (cur == NULL) {
                newnode->pre = tail;
                newnode->nxt = NULL;
                tail->nxt = newnode;
                tail = newnode;
            }
            else {
                newnode->pre = cur->pre;
                newnode->nxt = cur;
                cur->pre->nxt = newnode;
                cur->pre = newnode; 
            }
            len++;
        }
    }
    if (len != 0) printf("%d", len);
    else printf("Congratulations!");
    return 0;
}
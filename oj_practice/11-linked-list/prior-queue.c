#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define maxp 105
int *buf[maxp];
int head[maxp], len[maxp], c[maxp];
int cnt;
int maxd = -1;

void push(int val, int id) {
    if (len[val] >= c[val]) {
        int sz = len[val] - head[val];
        if (head[val] > 0) {
            memmove(buf[val], buf[val] + head[val], sz * sizeof(int));
            len[val] = sz;
            head[val] = 0;
        }
        if (len[val] >= c[val]) {
            int nc = c[val] ? c[val] * 2 : 2;
            int *nb = malloc(nc * sizeof(int));
            memcpy(nb, buf[val], sz * sizeof(int));
            free(buf[val]);
            buf[val] = nb;
            c[val] = nc;
        }
    }

    buf[val][len[val]++] = id;
    cnt++;
    if (val > maxd) maxd = val;
}

void pop(void) {
    while (maxd >= 0 && len[maxd] <= head[maxd]) maxd--;
    head[maxd]++;
    cnt--;
}

int kth(int p) {
    int sum = 0;
    for (int v = maxd; v >= 0; v--) {
        int sz = len[v] - head[v];
        if (sz <= 0) continue;
        if (sum + sz >= p)
            return buf[v][head[v] + (p - sum) - 1];
        sum += sz;
    }
    return -1;
}

int main(void) {
    char ord[16];
    while (scanf("%15s", ord) != EOF) {
        if (strcmp(ord, "push") == 0) {
            int id, val;
            scanf("%d %d", &id, &val);
            push(val, id);
        }
        else if (strcmp(ord, "pop") == 0) {
            pop();
        }
        else if (strcmp(ord, "is_empty") == 0) {
            printf(cnt == 0 ? "true\n" : "false\n");
        }
        else if (strcmp(ord, "size") == 0) {
            printf("%d\n", cnt);
        }
        else if (strcmp(ord, "cut") == 0) {
            int p;
            scanf("%d", &p);
            for (int i = 0; i < p; i++) {
                cnt -= (len[i] - head[i]);
                head[i] = len[i] = 0;
            }
            maxd = 100;
            while (maxd >= 0 && len[maxd] <= head[maxd]) maxd--;
        }
        else if (strcmp(ord, "print") == 0) {
            int p;
            scanf("%d", &p);
            printf("%d\n", kth(p));
        }
    }
    return 0;
}
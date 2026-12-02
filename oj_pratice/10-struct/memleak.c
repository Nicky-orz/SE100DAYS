#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define maxn 10005
typedef struct node{
    int val;
    int id;
}node;
int n;
node a[maxn];
int b[maxn];
int cmp(const void *a, const void *b) {
    const node x = *(const node*) a;
    const node y = *(const node*) b;
    if (x.val != y.val) return (x.val < y.val) - (x.val > y.val);
    else return (x.id > y.id) - (x.id < y.id);
}
int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i].val);
        a[i].id = i;
        b[i] = a[i].val;
    }
    qsort(a, n, sizeof(node), cmp);
    int ans = 0;
    while (1) {
        char ord[10] = {};
        ans++;
        scanf("%6s", ord);
        if (strcmp(ord, "malloc") == 0) {
            int t;
            scanf("%d", &t);
            if (a[0].val < t) break;
            a[0].val -= t;
            b[a[0].id] -= t;
            int i = 0;
            while (i + 1 < n && a[i].val < a[i + 1].val) {
                node te = a[i];
                a[i] = a[i + 1];
                a[i + 1] = te;
                i++;
            }
            while (i + 1 < n && a[i].val == a[i + 1].val && a[i].id > a[i + 1].id) {
                node te = a[i];
                a[i] = a[i + 1];
                a[i + 1] = te;
                i++;
            }
        }
        if (strcmp(ord, "print") == 0) {
            for (int i = 0; i < n; i++)
                printf("%d ", b[i]);
            printf("\n");
        }
    }
    printf("%d\n", ans);
    for (int i = 0; i < n; i++)
        printf("%d ", b[i]);
    printf("\n");
    return 0;
}
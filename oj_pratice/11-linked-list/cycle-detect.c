#include <stdio.h>
#include <stdlib.h>
#define maxn 100005
int n;
int list[maxn];
char *name[maxn];
int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        name[i] = malloc(25 * sizeof(char));
        scanf("%25s %d", name[i], &list[i]);
    }
    int c1 = 1, c2 = 1;
    while (c2 > 0 && c2 <= n && list[c2] != 0) {
        c1 = list[c1];
        c2 = list[list[c2]];
        if (c1 == c2) {
            c1 = 1;
            while (c1 != c2) {
                c1 = list[c1];
                c2 = list[c2];
            }
            if (c1 <= n) printf("%s", name[c1]);
            else printf("-1");
            return 0;
        }
    }
    printf("-1");
    return 0;
}
#include <stdio.h>
#include <string.h>
#define maxn 200005
int n;
int list[maxn], prelist[maxn];
int X[maxn], Y[maxn];
int id;
long long ans;
int abs(int x) {
    return x < 0? -x : x;
}
int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) 
        list[i] = prelist[i] = -1;
    list[0] = 0;
    prelist[0] = 0;
    for (int i = 0; i < n; i++) {
        char ord[10];
        scanf("%7s", ord);
        if (strcmp(ord, "watch") == 0)
            printf("%lld\n", ans);
        if (strcmp(ord, "insert") == 0) {
            int p, x, y;
            scanf("%d %d %d", &p, &x, &y);
            id++;
            X[id] = x, Y[id] = y;
            ans -= abs(X[list[p]] - X[p]) + abs(Y[list[p]] - Y[p]);
            ans += abs(X[p] - X[id]) + abs(Y[p] - Y[id]);
            ans += abs(X[id] - X[list[p]]) + abs(Y[id] - Y[list[p]]);   
            list[id] = list[p];
            prelist[id] = p;
            prelist[list[p]] = id;
            list[p] = id;
        }
        if (strcmp(ord, "delete") == 0) {
            int p;
            scanf("%d", &p);            
            int pre = prelist[p];
            int nxt = list[p];
            ans -= abs(X[nxt] - X[p]) + abs(Y[nxt] - Y[p]);
            ans -= abs(X[pre] - X[p]) + abs(Y[pre] - Y[p]);
            ans += abs(X[nxt] - X[pre]) + abs(Y[nxt] - Y[pre]);
            list[pre] = nxt;
            prelist[nxt] = pre;
        }
    }
    int cur = list[0];
    printf("0 ");
    while (cur != 0) {
        printf("%d ", cur);
        cur = list[cur];
    }
    return 0;
}
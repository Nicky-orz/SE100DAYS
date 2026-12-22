#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#define maxn 500005
typedef long long ll;
typedef struct node{
    ll x, y;
    ll val;
}node;
int n;
node a[maxn];
int cnt;
ll X[maxn], T[maxn], B[maxn],  Hp[maxn];
ll hpL[maxn], hpR[maxn], maxLT[maxn], maxRT[maxn], minRB[maxn], minLB[maxn];
int cmp(const void *a, const void *b) {
    const node x = *(const node*) a;
    const node y = *(const node*) b;
    return (x.x > y.x) - (x.x < y.x);
}

ll max(ll a, ll b) {
    return a > b? a : b;
}

ll min(ll a, ll b) {
    return a < b? a : b;
}
int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
        scanf("%lld %lld %lld", &a[i].x, &a[i].y, &a[i].val);
    qsort(a, n, sizeof(node), cmp);
    for (int i = 0; i < n; i++) {
        if (cnt == 0 || a[i].x != X[cnt - 1])
            X[cnt++] = a[i].x, B[cnt - 1] = a[i].y;
        T[cnt - 1] = max(T[cnt - 1], a[i].y);
        B[cnt - 1] = min(B[cnt - 1], a[i].y);
        Hp[cnt - 1] = max(Hp[cnt - 1], a[i].val);
    }
    for (int i = 0; i < cnt; i++)
        minLB[i] = minRB[i] = LLONG_MAX;
    hpL[0] = Hp[0];
    maxLT[0] = T[0];
    minLB[0] = B[0];
    for (int i = 1; i < cnt; i++) {
        hpL[i] = max(hpL[i - 1], Hp[i]);
        maxLT[i] = max(maxLT[i - 1], T[i]);
        minLB[i] = min(minLB[i - 1], B[i]);
    }
    hpR[cnt - 1] = Hp[cnt - 1];
    maxRT[cnt - 1] = T[cnt - 1];
    minRB[cnt - 1] = B[cnt - 1];
    for (int i = cnt - 2; i >= 0; i--) {
        hpR[i] = max(hpR[i + 1], Hp[i]);
        maxRT[i] = max(maxRT[i + 1], T[i]);
        minRB[i] = min(minRB[i + 1], B[i]);
    }
    ll ans = LLONG_MAX;
    for (int i = 0; i < cnt - 1; i++) {
        ll costL = (X[i] - X[0] + 1) * (maxLT[i] - minLB[i] + 1) * hpL[i];
        ll costR = (X[cnt - 1] - X[i + 1] + 1) * (maxRT[i + 1] - minRB[i + 1] + 1) * hpR[i + 1];
        ans = min(ans, costL + costR);
    }
    printf("%lld", ans);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 100005;
const int D = 10000;
int n;
ll a[maxn], b[maxn];

bool cmp(ll a, ll b) {
    return a > b;
}

bool check(ll m) {
    ll suma = 0, sumb = 0, pay = 0;
    int i = 0, j = 0;
    while (i < n && j < n && (sumb - pay < m || suma - pay < m)){
        if (suma - pay < m)
            suma += a[i++], pay += D;
        if (sumb - pay < m)
            sumb += b[j++], pay += D;
    }
    if (suma - pay >= m && sumb - pay >= m) return true;
    else return false;
}

int main() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        double t1 , t2;
        cin >> t1 >> t2;
        a[i] = llround(t1 * D);
        b[i] = llround(t2 * D);
    }
    sort(a, a + n, cmp);
    sort(b, b + n, cmp);
    ll l = 0, r = (ll) 1 << 62;
    while (l < r) {
        ll mid = l + (r - l) / 2;
        if (check(mid))
            l = mid + 1;
        else
            r = mid;
    }
    printf("%.4f", (double) (l - 1) / D);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 1005;
int n;
ll a[maxn];
ll ans;
int main() {
    ll t = 1;
    while (cin >> a[++n] && a[n] != EOF) t *= (ll)2;
    t /= (ll)2;
    for (int i = 1; i <= n; i++)
        ans += a[i] * t;
    cout << ans;
    return 0;
}
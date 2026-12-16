#include <bits/stdc++.h>
using namespace std;
const int maxn = 200005;
struct P{
    double x, y;
}a[maxn], t[maxn];
int n;
bool cmp(P a, P b) {
    return a.x < b.x;
}

double dis(P a, P b) {
    double x = a.x - b.x, y = a.y - b.y;
    return sqrt(x * x + y * y);
}

double solve(int l, int r) {
    if (l >= r) return 1e18;
    if (l + 1 == r) {
        if (a[l].y > a[r].y) swap(a[l], a[r]);
        return dis(a[l], a[r]);
    }
    int m = (r - l) / 2 + l;
    double mx = a[m].x;
    double d = min(solve(l, m), solve(m + 1, r));
    int a1 = l, b = m + 1, c = l;
    while (a1 <= m && b <= r) {
        if (a[a1].y > a[b].y) t[c++] = a[b++];
        else t[c++] = a[a1++];
    }
    while (a1 <= m) t[c++] = a[a1++];
    while (b <= r) t[c++] = a[b++];
    for (int i = l; i <= r; i++)
        a[i] = t[i];
    vector <P> v;
    for (int i = l; i <= r; i++)
        if (fabs(a[i].x - mx) < d)
            v.push_back(a[i]);
    for (int i = 0; i < (int)v.size(); i++) 
        for (int j = i + 1; j < (int)v.size() && v[j].y - v[i].y < d; j++)
            d = min(d, dis(v[i], v[j]));
    return d;
}
int main() {
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i].x >> a[i].y;
    sort(a + 1, a + n + 1, cmp);
    printf("%.4f", solve(1, n));
    return 0;
}
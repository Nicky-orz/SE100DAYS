#include <bits/stdc++.h>
using namespace std;
const int maxn = 5005;
struct P{
    int x, y;
}p[maxn];
bool cmp1(P a, P b) {
    return a.x < b.x;
}
bool cmp2(P a, P b) {
    return a.y < b.y;
}
int n, m, k;
int ans;
int main() {
    cin >> n >> m >> k;
    for (int i = 0; i < k; i++) {
        cin >> p[i].x >> p[i].y;
    }
    k++; p[k].x = p[k].y = 0;
    k++; p[k].x = n; p[k].y = m;
    k++; p[k].x = 0; p[k].y = m;
    k++; p[k].x = n; p[k].y = 0;
    sort(p, p + k, cmp1);
    for (int i = 0; i < k ; i++) {
        int up = m;
        int down = 0;
        for (int j = i + 1; j < k; j++) {
            ans = max(ans, (p[j].x - p[i].x) * (up - down));
            if (p[j].y > p[i].y) up = min(up, p[j].y);
            else if (p[j].y < p[i].y) down = max(down, p[j].y);
            else break;
        }
    }
    for (int i = k - 1; i >= 0; i--) {
        int up = m;
        int down = 0;
        for (int j = i - 1; j >= 0; j--) {
            ans = max(ans, (p[i].x - p[j].x) * (up - down));
            if (p[j].y > p[i].y) up = min(up, p[j].y);
            else if (p[j].y < p[i].y) down = max(down, p[j].y);
            else break;
        }
    }
    sort(p, p + k, cmp2);
    for (int i = 0; i + 1 < k; i++) {
        ans = max(ans, (p[i + 1].y - p[i].y) * m);
    }
        
    cout << ans;
    return 0;
}
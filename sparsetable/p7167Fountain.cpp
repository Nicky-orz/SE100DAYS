#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 100005;
const int lg = 18;
int n, q;
int d[maxn], c[maxn];
int nxt[maxn][lg];
ll sum[maxn][lg];
int main() {
    cin >> n >> q;
    for (int i = 1; i <= n; i++)
        cin >> d[i] >> c[i];
    stack <int> s;
    for (int i = 1; i <= n; i++) {
        while (!s.empty() && d[i] > d[s.top()]) {
            nxt[s.top()][0] = i;
            s.pop();
        }
        s.push(i);
        sum[i][0] = c[i];
    }
    for (int j = 1; j < lg; j++)
        for (int i = 1; i <= n; i++) {
            nxt[i][j] = nxt[nxt[i][j - 1]][j - 1];
            sum[i][j] = sum[i][j - 1] + sum[nxt[i][j - 1]][j - 1];
        }
    while (q--) {
        ll r, v;
        cin >> r >> v;
        for (int i = lg - 1; i >= 0; i--) {
            if (v > sum[r][i]) {
                v -= sum[r][i];
                r = nxt[r][i];
            }
        }
        cout << r << "\n";
    }
    return 0;
}
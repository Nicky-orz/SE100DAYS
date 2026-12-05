#include <bits/stdc++.h>
using namespace std;
const int maxn = 50005;
int n, q;
int t1[20][maxn], t2[20][maxn];
int logn[maxn];

int main() {
    logn[2] = 1;
    for (int i = 3; i < maxn; i++) logn[i] = logn[i / 2] + 1;
    cin >> n >> q;
    for (int i = 0; i < n; i++) {
        cin >> t1[0][i];
        t2[0][i] = t1[0][i];
    }
        
    for (int i = 1; i <= 16; i++)
        for (int j = 0; j + (1 << i) - 1 < n ; j++) {
            t1[i][j] = max(t1[i - 1][j], t1[i - 1][j +(1 << (i - 1))]);
            t2[i][j] = min(t2[i - 1][j], t2[i - 1][j +(1 << (i - 1))]);
        }
    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        int s = logn[b - a + 1];
        int maxd = max(t1[s][a], t1[s][b - (1 << s) + 1]);
        int mind = min(t2[s][a], t2[s][b - (1 << s) + 1]);
        cout << maxd - mind << "\n";
    }
    return 0;
}
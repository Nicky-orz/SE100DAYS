#include <bits/stdc++.h>
using namespace std;
const int maxn = 200005;
int n;
string p[205];
string s;
int pi[15];
bool vis[maxn];
vector <int> edg[maxn];
int main() {
    while (cin >> p[n] && p[n] != ".")
        n++;
    string t;
    while (cin >> t)
        s += t;
    int len = s.length();
    for (int k = 0; k < n; k++) {
        int j = 0;
        memset(pi, 0, sizeof(pi));
        int plen = p[k].length();
        for (int i = 1; i < plen; i++) {
            while (j > 0 && p[k][j] != p[k][i])
                j = pi[j - 1];
            if (p[k][j] == p[k][i]) j++;
            pi[i] = j;
        }
        j = 0;
        for (int i = 0; i < len; i++) {
            while (j > 0 && p[k][j] != s[i])
                j = pi[j - 1];
            if (p[k][j] == s[i]) j++;
            if (j == plen) {
                edg[i - plen + 1].push_back(i + 1);
                j = pi[j - 1];
            }
        }
    }
    int ans = 0;
    vis[0] = true;
    for (int i = 0; i <= len; i++) {
        if (vis[i]) {
            for (int e : edg[i])
                vis[e] = true;
            ans = i;
        }
    }
    cout << ans;
    return 0;
}
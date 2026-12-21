#include <bits/stdc++.h>
using namespace std;
const int maxn = 1000005;
string s, p;
int pi[maxn];
int main() {
    cin >> s >> p;
    int m = s.length();
    int n = p.length();
    int j = 0;
    for (int i = 1; i < n; i++) {
        while (j > 0 && p[i] != p[j])
            j = pi[j - 1];
        if (p[i] == p[j]) j++;
        pi[i] = j;
    }
    j = 0;
    for (int i = 0; i < m; i++) {
        while (j > 0 && s[i] != p[j])
            j = pi[j - 1];
        if (s[i] == p[j]) j++;
        if (j == n) {
            cout << i - n + 2 << '\n';
            j = pi[j - 1];
        }
    }
    for (int i = 0; i < n; i++)
        cout << pi[i] << " ";
    return 0;
}
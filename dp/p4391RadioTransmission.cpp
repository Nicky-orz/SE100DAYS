#include <bits/stdc++.h>
using namespace std;
const int maxn = 1000005;
string p;
int n;
int pi[maxn];
int main() {
    cin >> n >> p;
    int j = 0;
    for (int i = 1; i < n; i++) {
        while (j > 0 && p[i] != p[j])
            j = pi[j - 1];
        if (p[i] == p[j]) j++;
        pi[i] = j;
    }
    cout << n - pi[n - 1];
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
const int maxn = 250005;
int n;
int w[maxn];
stack <int> s;
int ans;
int main() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        int d;
        cin >> d >> w[i];
    }
    for (int i = 0; i < n; i++) {
        while (!s.empty() && w[i] < s.top()) s.pop();
        if (s.empty() || w[i] > s.top()) {
            ans++;
            s.push(w[i]);
        }
    }
    cout << ans;
    return 0;
}
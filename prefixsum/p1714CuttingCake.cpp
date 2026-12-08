#include <bits/stdc++.h>
using namespace std;
const int maxn = 500005;
int n, m;
int a[maxn];
int add[maxn];
int ans = -INT_MAX;
deque <int> q;
int main() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) add[i] = add[i - 1] + a[i];
    for (int i = 1; i <= n; i++) {
        while (!q.empty() && add[q.back()] >= add[i - 1]) q.pop_back();
        q.push_back(i - 1);
        while (!q.empty() && q.front() < i - m) q.pop_front();
        ans = max(ans, add[i] - add[q.front()]);
    }
    cout << ans;
    return 0;
}
/*
6 3
1 1 -1 -1 -1 -1
*/
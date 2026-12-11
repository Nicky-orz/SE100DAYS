#include <bits/stdc++.h>
using namespace std;
const int maxn = 200005;
int n;
int l, r;
int a[maxn];
int dp[maxn];
bool vis[maxn];
deque <int> q;
int main() {
    cin >> n >> l >> r;
    for (int i = 0; i < l; i++) cin >> a[i];
    dp[0] = a[0];
    for (int i = l; i <= n; i++) {
        cin >> a[i];
        while (!q.empty() && dp[i - l] > dp[q.back()]) q.pop_back();
        while (!q.empty() && q.front() < i - r) q.pop_front();
        q.push_back(i - l);
        if (i >= l) dp[i] = dp[q.front()] + a[i];
    }
    int ans = INT_MIN;
    for (int i = n - r + 1; i <= n; i++)
        if (((i + r - 1) / r) <= i / l) ans = max(ans, dp[i]);
    cout << ans;
    return 0;
}
//dp[i] = max(dp[i-l~i-r]) + a[i];
// kl <= i <= kr 
// i/r <= k <= i/l
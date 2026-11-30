#include <bits/stdc++.h>
using namespace std;
const int maxn = 50005;
int n, k;
int a[maxn];
int ans1[maxn], ans2[maxn];
int main() {
    cin >> n >> k;
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a, a + n);
    int l = 0, r = n - 1;
    for (int i = 0; i < n; i++) {
        while (l < i && a[i] - a[l] > k) l++;
        ans1[i] = max(ans1[i - 1], i - l + 1);
    }
    for (int i = n - 1; i > 0; i--) {
        while (i < r && a[r] - a[i] > k) r--;
        ans2[i] = max(ans2[i + 1], r - i + 1);
    }
    int ans = 0;
    for (int i = 0; i < n; i++)
        ans = max(ans, ans1[i] + ans2[i + 1]);
    cout << ans;
    return 0;
}
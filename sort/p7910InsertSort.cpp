#include <bits/stdc++.h>
using namespace std;
const int maxn = 8005;
struct node{
    int val;
    int id;
};
int n, q;
node a[maxn], sorted[maxn];
int pos[maxn];
bool cmp(node a, node b) {
    if (a.val != b.val) return a.val < b.val;
    else return a.id < b.id;
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    cin >> n >> q;
    for (int i = 1; i <= n; i++) {cin >> a[i].val; a[i].id = i; sorted[i] = a[i];}
    sort(sorted + 1, sorted + n + 1, cmp);
    for (int i = 1; i <= n; i++) pos[sorted[i].id] = i;
    for (int i = 1; i <= q; i++) {
        int ord;
        cin >> ord;
        if (ord == 1) {
            int x, y;
            cin >> x >> y;
            sorted[pos[x]].val = y;
            int t = pos[x];
            while (t < n && sorted[t].val > sorted[t + 1].val)
                swap(sorted[t], sorted[t + 1]), t++;
            while (t < n && sorted[t].val == sorted[t + 1].val && sorted[t].id > sorted[t + 1].id)
                swap(sorted[t], sorted[t + 1]), t++;
            t = pos[x];
            while (t > 1 && sorted[t].val < sorted[t - 1].val)
                swap(sorted[t], sorted[t - 1]), t--;
            while (t > 1 && sorted[t].val == sorted[t - 1].val && sorted[t].id < sorted[t - 1].id)
                swap(sorted[t], sorted[t - 1]), t--;
            for (int i = 1; i <= n; i++) pos[sorted[i].id] = i;
        }
        if (ord == 2) {
            int x;
            cin >> x;
            cout << pos[x]<< "\n";
        }
    }
    return 0;
}
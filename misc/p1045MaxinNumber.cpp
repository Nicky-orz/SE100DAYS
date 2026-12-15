#include <bits/stdc++.h>
using namespace std;
int p;
string ans;
string plu(string a, string b) {
    int t1[1005] = {};
    string ans;
    ans.clear();
    int len = min((int)(a.length() + b.length()), 500);
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    for (int i = 0; i < (int)a.length(); i++)
        for (int j = 0; j < (int)b.length(); j++) {
            t1[i + j] += (a[i] - '0') * (b[j] - '0');
        }
    for (int i = 0; i < len; i++)
        if (t1[i] >= 10) t1[i + 1] += t1[i] / 10, t1[i] %= 10;
    if (t1[len - 1] == 0) len--;
    for (int i = len - 1; i >= 0; i--)
        ans.push_back(t1[i] + '0');
    return ans;
}
int main() {
    cin >> p;
    cout << floor(p * log10(2)) + 1 << "\n";
    string te = "2";
    ans = "1";
    while (p > 0) {
        if (p & 1) ans = plu(ans, te);
        te = plu(te, te);
        p >>= 1;
    }
    int len = ans.length();
    if (ans[len - 1] == '0') 
        ans[len - 2]--, ans[len - 1] = '9';
    else
        ans[len - 1]--;
    int i = 0;
    for (; i < 500 - (int)ans.length(); i++) {
        if (i > 0 && i % 50 == 0) cout << "\n";
        cout << '0';
    }
        
    for (; i < 500; i++) {
        if (i > 0 && i % 50 == 0) cout << '\n';
        cout << ans[i-(500-ans.length())];
    }
    return 0;
}
//2**p = 10 ** x
// x = p log10(2)
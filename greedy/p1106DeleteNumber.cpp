#include <bits/stdc++.h>
using namespace std;
string s;
int n;
int main() {
    cin >> s >> n;
    int len = s.length();
    while (n--) {
        int i = 0;
        while (i + 1 < len && s[i] <= s[i + 1]) i++;
        s.erase(i, 1);
        len--;
    }
    int idx = 0;
    while (idx < len && s[idx] == '0') idx++;
    if (idx == len) cout << 0;
    else for (int i = idx; i < len; i++)
        cout << s[i];
    return 0;
}
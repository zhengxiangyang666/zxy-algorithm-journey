#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    string s;
    cin >> s;
    int n = (int)s.size();
    for (int len = n - (n & 1); len >= 0; len -= 2) {
        int half = len / 2;
        for (int l = 0; l + len <= n; ++l) {
            bool ok = true;
            for (int k = 0; k < half; ++k) {
                char a = s[l + k];
                char b = s[l + half + k];
                if (a != '?' && b != '?' && a != b) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                cout << len << '\n';
                return;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

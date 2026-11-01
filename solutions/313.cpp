#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n;
    cin >> n;
    for (int x = 0; x < 10; ++x) {
        int res = 7;
        string s = to_string(n - x);
        for (int i = 0; i < (int)s.length(); ++i) {
            if (s[i] >= '0' && s[i] <= '7') {
                res = min(res, '7' - s[i]);
            }
        }
        if (res <= x) {
            cout << x << endl;
            return;
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

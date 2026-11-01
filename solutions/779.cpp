#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    string s;
    cin >> n >> s;
    i64 a = 0, b = 0, ans = 0;
    for (int i = 0; i < n; ++i) {
        if (s[i] == '0') {
            a += i;
            b += n - i - 1;
        } else {
            a += b + 1;
            b = 0;
        }
        ans = max({ans, a, b});
    }
    cout << ans << endl;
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

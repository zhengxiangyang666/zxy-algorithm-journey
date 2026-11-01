#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int k, q;
    string s;
    cin >> k >> s;
    reverse(s.begin(), s.end());
    s = "$" + s;
    int n = (1 << k) - 1;
    vector<int> dp(1 << k);

    for (int i = n; i >= 1; --i) {
        if (i >= (1 << (k - 1))) {
            dp[i] = (s[i] == '?') ? 2 : 1;
        } else {
            dp[i] = 0;
            if (s[i] == '1' || s[i] == '?') dp[i] += dp[i << 1];
            if (s[i] == '0' || s[i] == '?') dp[i] += dp[i << 1 | 1];
        }
    }

    cin >> q;
    while (q--) {
        int p;
        char c;
        cin >> p >> c;
        p = n - p + 1;
        s[p] = c;
        while (p) {
            if (p >= (1 << (k - 1))) {
                dp[p] = (s[p] == '?') ? 2 : 1;
            } else {
                dp[p] = 0;
                if (s[p] == '1' || s[p] == '?') dp[p] += dp[p << 1];
                if (s[p] == '0' || s[p] == '?') dp[p] += dp[p << 1 | 1];
            }
            p >>= 1;
        }
        cout << dp[1] << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

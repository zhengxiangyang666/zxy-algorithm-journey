#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 500005;

i64 a[MAXN], b[MAXN], dp[MAXN];

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        dp[i] = 0;
    }
    for (int i = 1; i <= n; ++i) cin >> b[i];

    i64 s = 0, ss = 0;
    for (int i = 1; i <= n; ++i) {
        dp[0]++;
        ss++;
        if (a[i] == b[i]) {
            dp[a[i]] += dp[a[i] - 1];
            dp[a[i] - 1] = 0;
        }
        else {
            ss -= dp[a[i] - 1] + dp[b[i] - 1];
            dp[a[i] - 1] = 0;
            dp[b[i] - 1] = 0;
        }
        s += ss;
    }
    cout << s << endl;
    dp[0] = 0;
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

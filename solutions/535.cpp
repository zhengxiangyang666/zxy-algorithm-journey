#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 200005;
i64 a[N];
i64 L[N], R[N];
i64 dp[N][2];

void solve() {
    int n;
    i64 s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    if (n == 2) {
        cout << a[1] * a[2] << endl;
        return;
    }

    for (int i = 2; i <= n - 1; ++i) {
        if (a[i] >= 2 * s) {
            L[i] = s;
            R[i] = a[i] - s;
        } else {
            L[i] = max(0LL, a[i] - s);
            R[i] = a[i] - L[i];
        }
    }

    dp[2][0] = a[1] * L[2];
    dp[2][1] = a[1] * R[2];

    for (int i = 3; i <= n - 1; ++i) {
        dp[i][0] = min(
            dp[i - 1][0] + R[i - 1] * L[i],
            dp[i - 1][1] + L[i - 1] * L[i]
        );
        dp[i][1] = min(
            dp[i - 1][0] + R[i - 1] * R[i],
            dp[i - 1][1] + L[i - 1] * R[i]
        );
    }

    i64 ans = min(
        dp[n - 1][0] + R[n - 1] * a[n],
        dp[n - 1][1] + L[n - 1] * a[n]
    );
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}

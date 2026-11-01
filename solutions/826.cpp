#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const i64 INF = (i64)4e18;

void solve() {
    int n;
    i64 k;
    cin >> n >> k;

    vector<i64> l(n + 1), r(n + 1);
    for (int i = 1; i <= n; ++i) cin >> l[i];
    for (int i = 1; i <= n; ++i) cin >> r[i];

    i64 total = 0;
    for (int i = 1; i <= n; ++i) total += r[i] - l[i] + 1;

    if (total < k) {
        cout << -1 << endl;
        return;
    }

    i64 sum = 0;
    i64 one = 0, two = 0;
    i64 ans = INF;

    for (int i = 1; i <= n; ++i) {
        i64 len = r[i] - l[i] + 1;
        if (len == 1) {
            ++one;
        } else {
            ++two;
            sum += len;
        }

        if (sum >= k) {
            i64 need = len - (sum - k);
            ans = min(ans, (l[i] - 1) + need + two * 2);
            break;
        } else if (sum + one >= k) {
            ans = min(ans, r[i] + two * 2 + (k - sum) * 2);
        }
    }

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

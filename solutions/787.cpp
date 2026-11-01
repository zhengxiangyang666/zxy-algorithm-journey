#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n, q;
i64 v[MAXN], sum[MAXN], p[MAXN], tot;

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> v[i];
        sum[i] = sum[i - 1] + v[i];
        p[i] = (sum[i] - 1) / i + 1;  // ceil(sum[i] / i)
        tot += v[i];
    }
    for (int i = 1; i <= n; ++i) p[i] = max(p[i], p[i - 1]);

    cin >> q;
    while (q--) {
        i64 s;
        cin >> s;
        int l = 1, r = n, ans = -1;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (s >= p[mid] && mid * s >= tot) {
                ans = mid;
                r = mid - 1;
            }
            else {
                l = mid + 1;
            }
        }
        if (ans == -1) cout << -1 << endl;
        else cout << ans << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

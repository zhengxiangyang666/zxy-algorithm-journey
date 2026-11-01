#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n;
i64 a[MAXN], pre[MAXN], ans[MAXN];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i) pre[i] = pre[i - 1] + a[i];
    for (int i = 1; i <= n; ++i) ans[i] = 0;

    int i = n;
    for (int k = n; k >= 1; --k) {
        if (i < k) {
            ans[k] = 0;
            continue;
        }
        while (i >= k) {
            i64 sumRest = pre[i - 1] - pre[i - k];
            if (a[i] < sumRest) break;
            --i;
        }
        if (i >= k) ans[k] = pre[i] - pre[i - k];
        else ans[k] = 0;
    }

    for (int k = 1; k <= n; ++k) {
        cout << ans[k] << (k == n ? '\n' : ' ');
    }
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

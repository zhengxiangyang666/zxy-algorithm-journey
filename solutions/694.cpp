#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k;
    cin >> n >> k;

    vector<i64> a(n + 1), c(n + 1, 0);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    i64 now = 0, sum = 0, ans = 0;

    for (int i = n; i >= 1; --i) {
        int l = max(1, i - k + 1);
        int len = i - l + 1;

        a[i] -= sum;
        i64 need = (a[i] + len - 1) / len;

        if (need > 0) {
            ans += need;
            sum += 1LL * len * need;
            now += need;
            c[l] += need;
        }

        sum -= now;
        now -= c[i];
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

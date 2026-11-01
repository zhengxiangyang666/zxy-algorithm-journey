#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int INF = 0x3f3f3f3f;

int m, n, k, t;
int a[200005];
int lx[200005], rx[200005], dx[200005];
int f[200005];

bool cmp(int x, int y) {
    return x > y;
}

bool check(int x) {
    int mn = a[x];
    int res = n + 1;

    for (int i = 1; i <= n; ++i) f[i] = 0;

    for (int i = 1; i <= k; ++i) {
        if (dx[i] > mn) {
            f[lx[i]]++;
            f[rx[i]]--;
        }
    }

    for (int i = 1; i <= n; ++i) {
        f[i] += f[i - 1];
        if (f[i]) res += 2;
    }

    return res <= t;
}

void solve() {
    cin >> m >> n >> k >> t;
    for (int i = 1; i <= m; ++i) cin >> a[i];
    a[0] = INF;
    sort(a + 1, a + m + 1, cmp);

    for (int i = 1; i <= k; ++i) {
        cin >> lx[i] >> rx[i] >> dx[i];
        lx[i]--;
    }

    int l = 0, r = m, ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

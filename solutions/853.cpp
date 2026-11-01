#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 500005;
const int MAXLOG = 20;
int n, q;
i64 d1[MAXN];
i64 d2[MAXLOG][MAXN];
void add(int l, int r) {
    if (l > r) return;
    int len = r - l + 1;
    if (len == 1) {
        d1[l] += 1;
        d1[l + 1] -= 2;
        d1[l + 2] += 1;
    }
    else {
        d1[l] += 1;
        d1[r + 1] -= len + 1;
        d1[r + 2] += len;
    }
    for (int a = 1; a < MAXLOG; ++a) {
        int step = 1 << a;
        int first = l + step - 1;
        if (first > r) continue;
        int most = (r - l + 1) / step;
        int outpos = l + (most + 1) * step - 1;
        i64 val = step;
        d2[a][first] += val;
        if (outpos <= n) {
            d2[a][outpos] -= val;
            d2[a][outpos] -= val * most;
            if (outpos + step <= n) {
                d2[a][outpos + step] += val * most;
            }
        }
    }
}

void solve() {
    cin >> n >> q;

    for (int i = 0; i <= n + 2; ++i) d1[i] = 0;
    for (int a = 0; a < MAXLOG; ++a) {
        for (int i = 0; i <= n + 2; ++i) d2[a][i] = 0;
    }

    while (q--) {
        int l, r;
        cin >> l >> r;
        add(l, r);
    }

    vector<i64> ans(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        d1[i] += d1[i - 1];
    }
    for (int i = 1; i <= n; ++i) {
        d1[i] += d1[i - 1];
        ans[i] += d1[i];
    }

    for (int a = 1; a < MAXLOG; ++a) {
        int step = 1 << a;
        for (int i = 1; i <= n; ++i) {
            if (i - step >= 1) d2[a][i] += d2[a][i - step];
        }
        for (int i = 1; i <= n; ++i) {
            if (i - step >= 1) d2[a][i] += d2[a][i - step];
        }
        i64 mult = 1LL << (a - 1);
        for (int i = 1; i <= n; ++i) {
            ans[i] += d2[a][i] * mult;
        }
    }
    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << (i == n ? '\n' : ' ');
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

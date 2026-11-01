#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int LOG = 20;
int lg[MAXN];
i64 a[MAXN], d[MAXN];
i64 st[MAXN][LOG];

i64 gcd(i64 x, i64 y) {
    return y ? gcd(y, x % y) : x;
}

i64 query(int L, int R) {
    int len = R - L + 1;
    int k = lg[len];
    return gcd(st[L][k], st[R - (1 << k) + 1][k]);
}

void solve() {
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    for (int i = 2; i <= n; ++i) d[i] = abs(a[i] - a[i - 1]);

    for (int i = 1; i <= n; ++i) st[i][0] = (i >= 2 ? d[i] : 0);
    for (int j = 1; (1 << j) <= n; ++j) {
        for (int i = 1; i + (1 << j) - 1 <= n; ++i) {
            st[i][j] = gcd(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
        }
    }

    while (q--) {
        int l, r;
        cin >> l >> r;
        if (l == r) {
            cout << 0 << endl;
            continue;
        }
        i64 g = query(l + 1, r);
        cout << g << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 2; i < MAXN; ++i) lg[i] = lg[i / 2] + 1;

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}

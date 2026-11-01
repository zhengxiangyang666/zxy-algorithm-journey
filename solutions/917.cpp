#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n, T;
int a[MAXN], b[MAXN], c[MAXN];
int posb[MAXN], posc[MAXN];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];
    for (int i = 1; i <= n; ++i) cin >> c[i];

    for (int i = 1; i <= n; ++i) {
        posb[b[i]] = i;
        posc[c[i]] = i;
    }
    int ans = 0;
    int mxab = 0, mxac = 0, mxbc = 0;
    for (int i = 1; i <= n; ++i) {
        mxab = max(mxab, posb[a[i]]);
        mxac = max(mxac, posc[a[i]]);
        mxbc = max(mxbc, posc[b[i]]);
        if (mxab == i || mxac == i || mxbc == i) ++ans;
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}

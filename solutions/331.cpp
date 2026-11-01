#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n, d;
int a[MAXN], b[MAXN], c[MAXN], d0[MAXN];
i64 ans, res;

void calc(int x, int y) {
    res = 0;
    b[0] = 0;
    int cur = b[x - 1];
    for (int i = x; i <= x + 1; ++i) {
        int aa = c[cur];
        int bb = c[b[i]];
        if (bb >= aa) res += bb - aa - 1;
        else res += n + bb - aa - 1;
        cur = b[i];
    }
    int st = y + (y == x + 1);
    cur = b[st - 1];
    for (int i = st; i <= min(n, y + 1); ++i) {
        int aa = c[cur];
        int bb = c[b[i]];
        if (bb >= aa) res += bb - aa - 1;
        else res += n + bb - aa - 1;
        cur = b[i];
    }
}

void solve() {
    cin >> n >> d;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        c[a[i]] = i;
    }
    for (int i = 1; i <= n; ++i) {
        cin >> b[i];
        d0[b[i]] = i;
    }

    b[0] = 0;
    --d;
    int cur = b[0];
    ans = 0;
    for (int i = 1; i <= n; ++i) {
        int aa = c[cur];
        int bb = c[b[i]];
        if (bb >= aa) ans += bb - aa - 1;
        else ans += n + bb - aa - 1;
        cur = b[i];
    }
    cout << ans << endl;

    while (d--) {
        int c0, x, y;
        cin >> c0 >> x >> y;
        if (c0 == 1) {
            int aa = d0[a[x]];
            int bb = d0[a[y]];
            calc(min(aa, bb), max(aa, bb));
            ans -= res;
            swap(c[a[x]], c[a[y]]);
            swap(a[x], a[y]);
            calc(min(aa, bb), max(aa, bb));
            ans += res;
        } else {
            calc(x, y);
            ans -= res;
            swap(d0[b[x]], d0[b[y]]);
            swap(b[x], b[y]);
            calc(x, y);
            ans += res;
        }
        cout << ans << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

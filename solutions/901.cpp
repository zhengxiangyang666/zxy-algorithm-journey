#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
    int n;
    cin >> n;
    vector<ll> a(n), b(n);
    ll sum = 0;
    for (auto &x : a) {
        cin >> x;
        sum += x;
    }

    b[0] = a[0];
    for (int i = 1; i < n; i++) b[i] = a[i] - b[i - 1];

    ll t;
    if (n & 1) {
        t = b[n - 1] / 2;
    } else {
        ll l = -(1LL << 60), r = (1LL << 60);
        ll A = -(1LL << 60), B = -(1LL << 60);
        for (int i = 0; i < n; i++) {
            if (i & 1) {
                l = max(l, -b[i]);
                B = max(B, b[i]);
            } else {
                r = min(r, b[i]);
                A = max(A, b[i]);
            }
        }
        t = min(r, max(l, (A - B) / 2));
    }

    ll mx = 0;
    for (int i = 0; i < n; i++) {
        b[i] += (i & 1 ? t : -t);
        mx = max(mx, b[i]);
    }

    cout << max(mx, (sum / 2 + n - 2) / (n - 1)) << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int N = 3005;
int n, id[N], up[N], dn[N];
i64 a[N], b[N], c[N];

bool cmp(int x, int y) { return c[x] < c[y]; }

bool ok(int x, int y) {
    if (a[x] == a[y]) return b[x] == b[y] && c[x] != c[y];
    if (a[x] <= a[y]) return false;
    i64 db = b[x] - b[y], da = a[x] - a[y], dc = c[x] - c[y];
    return (__int128)db * db - (__int128)4 * da * dc < 0;
}

void solve() {
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i] >> c[i];
        id[i] = i;
        up[i] = 1;
        dn[i] = 1;
    }
    sort(id, id + n, cmp);
    for (int x = 0; x < n; ++x) {
        int i = id[x];
        for (int y = 0; y < x; ++y) {
            int j = id[y];
            if (ok(i, j)) up[i] = max(up[i], up[j] + 1);
        }
    }
    for (int x = n - 1; x >= 0; --x) {
        int i = id[x];
        for (int y = x + 1; y < n; ++y) {
            int j = id[y];
            if (ok(j, i)) dn[i] = max(dn[i], dn[j] + 1);
        }
    }
    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << up[i] + dn[i] - 1;
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

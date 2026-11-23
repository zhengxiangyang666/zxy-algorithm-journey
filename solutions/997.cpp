#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;

using i64 = long long;

int n;
i64 a[MAXN], b[MAXN], f[MAXN], g[MAXN];

i64 gcd(i64 x, i64 y) {
    return y ? gcd(y, x % y) : x;
}

bool chk(i64 p) {
    int sz = 0;
    for (int i = 1; i <= n; i++)
        if (a[i] % p) b[++sz] = a[i];
    f[0] = 0;
    for (int i = 1; i <= sz; i++) f[i] = gcd(f[i - 1], b[i]);
    g[sz + 1] = 0;
    for (int i = sz; i >= 1; i--) g[i] = gcd(g[i + 1], b[i]);
    for (int i = 1; i <= sz; i++)
        if (gcd(f[i - 1], g[i + 1]) != 1) return true;
    return false;
}
void solve() {
    cin >> n;
    i64 G = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        G = gcd(G, a[i]);
    }
    for (int i = 1; i <= n; i++) a[i] /= G;
    for (int ps = 1; ps <= 2; ps++) {
        i64 x = a[ps];
        for (i64 i = 2; i * i <= x; i++) {
            if (x % i) continue;
            if (chk(i)) {
                cout << "YES\n";
                return;
            }
            while (x % i == 0) x /= i;
        }
        if (x > 1 && chk(x)) {
            cout << "YES\n";
            return;
        }
    }
    cout << "NO\n";
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

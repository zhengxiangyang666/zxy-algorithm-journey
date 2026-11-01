#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int n, k;
void solve() {
    cin >> n >> k;
    vector<i64> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    long double l = 0, r = n, C = 0;
    while (r - l > 1e-12 * r) {
        C = (l + r) / 2;
        long double s = 0;
        for (int i = 1; i <= n; i++) {
            long double t = a[i] * C;
            s += t / (1 + t);
        }
        if (s < k) l = C;
        else r = C;
    }
    cout << fixed << setprecision(10);
    for (int i = 1; i <= n; i++) {
        long double t = a[i] * C;
        cout << t / (1 + t) << '\n';
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int n;
vector<int> a, t;
double ansL;

bool check(double T) {
    double L = -1e18, R = 1e18;
    for (int i = 0; i < n; ++i) {
        if (T < t[i]) return false;
        double d = T - t[i];
        double l_i = a[i] - d;
        double r_i = a[i] + d;
        L = max(L, l_i);
        R = min(R, r_i);
        if (L > R) return false;
    }
    ansL = L;
    return true;
}

void solve() {
    cin >> n;
    a.resize(n);
    t.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> t[i];

    double low = 0.0, high = 2e9;
    for (int iter = 0; iter < 100; ++iter) {
        double mid = (low + high) / 2.0;
        if (check(mid)) high = mid;
        else low = mid;
    }
    check(high);
    cout << fixed << setprecision(10) << ansL << endl;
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

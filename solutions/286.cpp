#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n;
    cin >> n;
    vector<int> x(n), y(n);
    for (int i = 0; i < n; ++i) cin >> x[i] >> y[i];

    if (n <= 2) {
        cout << n << '\n';
        return;
    }

    vector<int> xs = x, ys = y;
    sort(xs.begin(), xs.end());
    sort(ys.begin(), ys.end());

    int ans = (xs.back() - xs.front() + 1) * (ys.back() - ys.front() + 1);

    for (int i = 0; i < n; ++i) {
        int minx = xs.front(), maxx = xs.back();
        if (x[i] == minx) minx = xs[1];
        if (x[i] == maxx) maxx = xs[n - 2];

        int miny = ys.front(), maxy = ys.back();
        if (y[i] == miny) miny = ys[1];
        if (y[i] == maxy) maxy = ys[n - 2];

        int lenx = maxx - minx + 1;
        int leny = maxy - miny + 1;
        int area = lenx * leny;

        if (area == n - 1) {
            ans = min(ans, min((lenx + 1) * leny, lenx * (leny + 1)));
        } else {
            ans = min(ans, area);
        }
    }

    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

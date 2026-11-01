#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> last(n, -1);
    for (int i = 0; i < m; ++i) {
        int x, y;
        cin >> x >> y;
        --x; --y;
        if (x > y) swap(x, y);
        last[y] = max(last[y], x);
    }
    i64 ans = 0;
    int mx = -1;
    for (int r = 0; r < n; ++r) {
        mx = max(mx, last[r]);
        ans += r - mx;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

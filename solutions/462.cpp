#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    int mx = 0, id = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        if (abs(a[i]) > abs(mx)) {
            mx = a[i];
            id = i;
        }
    }
    if (mx == 0) {
        cout << 0 << '\n';
        return;
    }
    vector<pair<int, int>> ops;
    for (int i = 1; i <= n; i++) {
        if (i == id) continue;
        ops.push_back({ i, id });
    }
    if (a[id] > 0) {
        for (int i = 2; i <= n; i++) {
            ops.push_back({ i, i - 1 });
        }
    }
    else {
        for (int i = n; i > 1; i--) {
            ops.push_back({ i - 1, i });
        }
    }

    cout << ops.size() << '\n';
    for (auto [x, y] : ops) {
        cout << x << ' ' << y << '\n';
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

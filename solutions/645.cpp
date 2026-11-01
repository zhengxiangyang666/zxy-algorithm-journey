#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m, x, y;
    cin >> n >> m >> x >> y;

    vector<int> a(x), b(y);
    for (int i = 0; i < x; ++i) cin >> a[i];
    for (int i = 0; i < y; ++i) cin >> b[i];

    unordered_map<int, int> type;
    for (int v : a) type[v] |= 1;
    for (int v : b) type[v] |= 2;

    vector<pair<int, int>> items(type.begin(), type.end());
    sort(items.begin(), items.end(), [](const pair<int, int>& p, const pair<int, int>& q) {
        return p.first > q.first;
    });

    i64 ans = 0;
    int cntA = 0, cntB = 0, total = 0;

    for (auto &p : items) {
        int val = p.first, t = p.second;
        if (total == n + m - 1) break;

        if (t == 3) {
            ans += val;
            ++total;
        } else if (t == 1) {
            if (cntA < n) {
                ++cntA;
                ans += val;
                ++total;
            }
        } else {
            if (cntB < m) {
                ++cntB;
                ans += val;
                ++total;
            }
        }
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();

    return 0;
}

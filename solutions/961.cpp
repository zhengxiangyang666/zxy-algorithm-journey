#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 1e5 + 5;
int n, m, q;
i64 score[MAXN];
void solve() {
    cin >> n >> m >> q;
    int cur = 0, tot = m;
    for (int i = 1; i <= m; i++) score[i] = 0;
    vector<int> vis(m + 1, 0), tmp;
    while (q--) {
        int op, x, id;
        cin >> op;
        if (op == 1) {
            cin >> x;
            cur = x;
            tot = m;
            for (int k : tmp) vis[k] = 0;
            tmp.clear();
        } else if (op == 2) {
            cin >> id >> x;
            if (x != cur || vis[id]) continue;
            vis[id] = 1;
            score[id] += tot--;
            tmp.push_back(id);
        } else {
            cin >> id >> x;
            if (x != cur || vis[id]) continue;
            vis[id] = -1;
            tmp.push_back(id);
        }
    }
    vector<pair<i64, int>> v;
    for (int i = 1; i <= m; i++) v.push_back({-score[i], i});
    sort(v.begin(), v.end());
    for (auto &e : v) cout << e.second << ' ' << -e.first << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

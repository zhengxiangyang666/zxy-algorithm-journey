#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

struct Node {
    int x, id;
};

bool cmp(const Node& a, const Node& b) {
    return a.x < b.x;
}

void solve() {
    int n, m;
    cin >> n >> m;
    vector<Node> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i].x;
        a[i].id = i;
    }
    sort(a.begin() + 1, a.end(), cmp);

    if (m * 2 > n) {
        cout << -1 << '\n';
        return;
    }

    vector<pair<int, int>> ans;

    if (m == 0) {
        for (int i = n - 1; i >= 1; --i) {
            ans.push_back({a[i].id, a[n].id});
            a[n].x -= a[i].x;
            if (a[n].x <= 0) {
                cout << (int)ans.size() + i - 1 << '\n';
                for (int j = 1; j < i; ++j) {
                    cout << a[j].id << ' ' << a[j + 1].id << '\n';
                }
                for (auto &p : ans) {
                    cout << p.first << ' ' << p.second << '\n';
                }
                return;
            }
        }
        cout << -1 << '\n';
    } else {
        for (int i = 1; i <= n - 2 * m; ++i) {
            ans.push_back({a[i].id, a[i + 1].id});
        }
        for (int i = n - m + 1; i <= n; ++i) {
            ans.push_back({a[i].id, a[i - m].id});
        }
        cout << ans.size() << '\n';
        for (auto &p : ans) {
            cout << p.first << ' ' << p.second << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}

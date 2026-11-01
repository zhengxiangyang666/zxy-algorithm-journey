#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<pair<int, int>> edges;
    for (int i = 2; i <= n; ++i) {
        cout << "? " << 1 << " " << i << endl;
        int ans;
        cin >> ans;
        int u = 1, v = i;
        while (ans != u && ans != v) {
            u = ans;
            cout << "? " << u << " " << v << endl;
            cin >> ans;
        }
        edges.push_back({u, v});
    }
    cout << "! ";
    for (auto &e : edges) {
        cout << e.first << " " << e.second << " ";
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

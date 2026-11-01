#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> g(n);
        vector<int> deg(n, 0);
        for (int i = 0; i < n-1; ++i) {
            int u, v;
            cin >> u >> v;
            --u; --v;
            g[u].push_back(v);
            g[v].push_back(u);
            deg[u]++;
            deg[v]++;
        }
        if (n <= 3) {
            cout << 0 << '\n';
            continue;
        }
        int leaves = 0;
        for (int i = 0; i < n; ++i) {
            if (deg[i] == 1) leaves++;
        }
        int max_neighbor_leaves = 0;
        for (int i = 0; i < n; ++i) {
            int cnt = 0;
            for (int v : g[i]) {
                if (deg[v] == 1) cnt++;
            }
            max_neighbor_leaves = max(max_neighbor_leaves, cnt);
        }
        cout << leaves - max_neighbor_leaves << '\n';
    }
    return 0;
}

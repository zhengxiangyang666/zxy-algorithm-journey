#include<bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;

    vector<int> parent(n + 1);
    int root = -1;
    for (int i = 1; i <= n; i++) {
        cin >> parent[i];
        if (parent[i] == i) root = i;
    }

    vector<int> p(n + 1);
    for (int i = 1; i <= n; i++) cin >> p[i];

    vector<int> rk(n + 1);
    for (int i = 1; i <= n; i++) rk[p[i]] = i;

    if (rk[root] != 1) {
        cout << -1 << endl;
        return;
    }
    for (int i = 1; i <= n; i++) {
        if (i == root) continue;
        if (rk[parent[i]] > rk[i]) {
            cout << -1 << endl;
            return;
        }
    }

    vector<int> dist(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        if (i == root) continue;
        dist[i] = rk[i] - 1;
    }

    // 修改输出部分，输出所有 n 个权值
    for (int i = 1; i <= n; i++) {
        if (i > 1) cout << ' ';
        if (i == root) cout << 0;
        else cout << dist[i] - dist[parent[i]];
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

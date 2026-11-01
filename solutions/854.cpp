#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 1005;
int n, m;
int a[MAXN][MAXN], b[MAXN][MAXN];
vector<int> g[MAXN << 1];
bool must[MAXN << 1], vis[MAXN << 1], in[MAXN << 1];
bool dfs(int u) {
    if (in[u]) return false;
    in[u] = true;
    for (int v : g[u]) {
        if (!vis[v] && !dfs(v)) return false;
    }
    in[u] = false;
    vis[u] = true;
    return true;
}
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> b[i][j];
    for (int t = 30; t >= 0; --t) {
        int total = n + m;
        for (int i = 1; i <= total; ++i) {
            must[i] = vis[i] = in[i] = false;
            g[i].clear();
        }
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                int A = (a[i][j] >> t) & 1;
                int B = (b[i][j] >> t) & 1;
                if (B) g[i].push_back(j + n);
                else g[j + n].push_back(i);
                if (A && !B) must[i] = true;
                if (!A && B) must[j + n] = true;
            }
        }
        for (int i = 1; i <= total; ++i) {
            if (must[i] && !dfs(i)) {
                cout << "No" << endl;
                return;
            }
        }
    }
    cout << "Yes" << endl;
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

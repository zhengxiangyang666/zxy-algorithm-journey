#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXM = 400005;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int indeg[MAXN];

void add_edge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
    indeg[v]++;
}

void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> b(n, vector<int>(n, 0));
    for (int k = 0; k < m; ++k) {
        int o, i, j;
        cin >> o >> i >> j;
        --i; --j;
        b[i][j] = b[j][i] = o;
    }

    tot = 0;
    for (int i = 0; i < n; ++i) head[i] = 0, indeg[i] = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (b[i][i] == 1 && b[j][j] == 2) {
                if (b[i][j] == 1) {
                    add_edge(j, i);
                } else if (b[i][j] == 2) {
                    add_edge(i, j);
                }
            }
        }
    }

    queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }

    vector<int> ans(n);
    int cnt = 0;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (b[u][u] == 1) ans[u] = ++cnt;
        else ans[u] = -(++cnt);

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (--indeg[v] == 0) q.push(v);
        }
    }

    if (cnt != n) {
        cout << "NO\n";
        return;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            if (b[i][j] == 1 && ans[i] + ans[j] < 0) {
                cout << "NO\n";
                return;
            }
            if (b[i][j] == 2 && ans[i] + ans[j] >= 0) {
                cout << "NO\n";
                return;
            }
        }
    }

    cout << "YES\n";
    for (int i = 0; i < n; ++i) {
        cout << ans[i] << (i + 1 == n ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

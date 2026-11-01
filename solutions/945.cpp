#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using i64 = long long;
int n, m, q;
const int MAXN = 200005;
vector<int> e[MAXN];
int f[MAXN][2];
int deg[MAXN];
void solve() {
    cin >> n >> m >> q;
    for (int i = 1; i <= n; i++) {
        e[i].clear();
        f[i][0] = f[i][1] = 1;
        deg[i] = 0;
    }
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        e[v].push_back(u);
        deg[u]++;
    }
    queue<int> Q;
    while (q--) {
        int op, u;
        cin >> op >> u;
        if (op == 1) {
            if (f[u][0]) {
                f[u][0] = 0;
                deg[u] = 0;
                for (int p : e[u]) {
                    if (f[p][1]) {
                        f[p][1] = 0;
                        Q.push(p);
                    }
                }
            }
            if (f[u][1]) {
                f[u][1] = 0;
                Q.push(u);
            }
            while (!Q.empty()) {
                int v = Q.front();
                Q.pop();
                for (int p : e[v]) {
                    if (!f[p][0]) continue;
                    deg[p]--;
                    if (!deg[p]) {
                        f[p][0] = 0;
                        for (int w : e[p]) {
                            if (f[w][1]) {
                                f[w][1] = 0;
                                Q.push(w);
                            }
                        }
                    }
                }
            }
        } else {
            cout << (f[u][0] ? "YES" : "NO") << endl;
        }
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

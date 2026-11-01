#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 2005;

int n, m;
i64 p[MAXN];
int in[MAXN], du[MAXN];
vector<int> g[MAXN];
priority_queue<pair<i64, int>> q;

void topo(int x) {
    while (!q.empty()) q.pop();

    for (int i = 1; i <= n; ++i) {
        du[i] = in[i];
        if (du[i] == 0 && i != x) {
            q.push({p[i], i});
        }
    }

    for (int i = n; i >= 1; --i) {
        if (q.empty() || q.top().first < i) {
            cout << i << ' ';
            break;
        }
        int u = q.top().second;
        q.pop();
        for (int v : g[u]) {
            if (v != x && du[v] > 0) {
                --du[v];
                if (du[v] == 0) {
                    q.push({p[v], v});
                }
            }
        }
    }
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> p[i];
    for (int i = 0; i < m; ++i) {
        int x, y;
        cin >> x >> y;
        g[y].push_back(x);
        ++in[x];
    }
    for (int i = 1; i <= n; ++i) {
        topo(i);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

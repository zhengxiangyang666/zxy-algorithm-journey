#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 60005;
const int MAXC = 26 * 26;
const int INF = 1e9;

int n, len, tot;
int f[MAXN], t[MAXN];
int dist[MAXN + MAXC], ans[MAXN], nrst[MAXN];
string s;
vector<pair<int, int>> g[MAXN + MAXC];
deque<int> q;

void bfs(int start) {
    for (int i = 1; i <= tot; ++i) dist[i] = INF;
    q.clear();
    q.push_back(start);
    dist[start] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop_front();
        for (auto &pr : g[u]) {
            int v = pr.first, w = pr.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) q.push_front(v);
                else q.push_back(v);
            }
        }
    }
}

void solve() {
    cin >> s >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> f[i] >> t[i];
        ans[i] = abs(f[i] - t[i]);
    }

    len = s.size();
    tot = len - 1 + MAXC;
    s = "*" + s;

    for (int i = 1; i <= len - 2; ++i) {
        g[i].push_back({i + 1, 1});
        g[i + 1].push_back({i, 1});
    }

    for (int i = 1; i <= len - 1; ++i) {
        int id = (s[i] - 'a') * 26 + (s[i + 1] - 'a');
        int u = len - 1 + id + 1;
        g[i].push_back({u, 0});
        g[u].push_back({i, 1});
    }
    for (int id = 0; id < MAXC; ++id) {
        int src = len - 1 + id + 1;
        if (g[src].empty()) continue;
        bfs(src);
        int lst = 0;
        for (auto &pr : g[src]) {
            int node = pr.first;
            if (lst == 0) {
                for (int i = 1; i <= node; ++i) nrst[i] = abs(node - i);
            } else {
                for (int i = lst + 1; i <= node; ++i)
                    nrst[i] = min(abs(i - lst), abs(i - node));
            }
            lst = node;
        }
        for (int i = lst + 1; i <= len - 1; ++i) nrst[i] = abs(i - lst);

        for (int i = 1; i <= n; ++i)
            ans[i] = min(ans[i], nrst[f[i]] + dist[t[i]]);
    }

    for (int i = 1; i <= n; ++i) cout << ans[i] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

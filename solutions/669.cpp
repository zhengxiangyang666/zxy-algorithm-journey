#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;

int n, m;
vector<i64> a;
vector<vector<int>> adj;
unordered_map<i64, int> memo;

i64 dfs(int u, i64 preVal) {
    i64 key = ((i64)u << 32) ^ preVal;
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;

    i64 res = 1;
    for (int v : adj[u]) {
        if (a[v] == preVal + a[u]) {
            res = (res + dfs(v, a[u])) % MOD;
        }
    }
    memo[key] = (int)res;
    return res;
}

void solve() {
    cin >> n >> m;
    a.resize(n + 1);
    adj.assign(n + 1, {});
    vector<pair<int, int>> edges;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        edges.push_back({u, v});
    }
    memo.clear();
    i64 ans = 0;
    for (auto &e : edges) {
        ans = (ans + dfs(e.second, a[e.first])) % MOD;
    }
    cout << ans << '\n';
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

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;

int n, m;
vector<i64> a;
vector<vector<int>> adj;
unordered_map<i64, int> memo;

bool cmpEdge(const pair<int,int>& x, const pair<int,int>& y) {
    if (a[x.first] != a[y.first]) return a[x.first] < a[y.first];
    return a[x.second] < a[y.second];
}

i64 dfs(int u, i64 preVal) {
    i64 key = ((i64)u << 32) ^ preVal;
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;

    i64 res = 1;
    for (int v : adj[u]) {
        if (a[v] == preVal + a[u]) {
            res = (res + dfs(v, a[u])) % MOD;
        }
    }
    memo[key] = (int)res;
    return res;
}

void solve() {
    cin >> n >> m;
    a.resize(n + 1);
    adj.assign(n + 1, {});
    vector<pair<int, int>> edges;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        edges.push_back({u, v});
    }

    sort(edges.begin(), edges.end(), cmpEdge);

    memo.clear();
    i64 ans = 0;
    for (auto &e : edges) {
        ans = (ans + dfs(e.second, a[e.first])) % MOD;
    }
    cout << ans << '\n';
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

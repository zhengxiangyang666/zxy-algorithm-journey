#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
int sz[MAXN], deep[MAXN];
int deg[MAXN];
int pos;
bool flag;
vector<pair<int, int>> eg;
void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
void dfs(int u, int f) {
    sz[u] = 1;
    deep[u] = deep[f] + 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs(v, u);
        int depth = deep[u];
        if (deg[v] == 1 && !flag) {   // 只翻转叶子边
            flag = true;
            depth -= 1;
        }
        if (depth % 2) {
            eg.push_back({v, u});
        } else {
            eg.push_back({u, v});
        }
    }
}
void solve() {
    int n;
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; i++) {
        head[i] = 0;
        deg[i] = 0;
    }
    eg.clear();
    flag = false;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        add(u, v);
        add(v, u);
        deg[u]++;
        deg[v]++;
    }
    bool star = false;
    for (int i = 1; i <= n; i++) {
        if (deg[i] == n - 1) {
            star = true;
            break;
        }
    }
    if (star) {
        cout << "NO" << endl;
        return;
    }
    pos = 0;
    for (int i = 1; i <= n; i++) {
        if (deg[i] >= 2) {
            pos = i;
            break;
        }
    }
    deep[0] = 0;
    dfs(pos, 0);
    cout << "YES" << endl;
    for (auto &p : eg) {
        cout << p.first << ' ' << p.second << endl;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

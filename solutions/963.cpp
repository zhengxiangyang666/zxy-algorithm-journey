#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
int n, m, k;
int flag[MAXN];
bool vis[MAXN];
vector<int> e[MAXN];
vector<int> ans1[MAXN];
vector<int> ord;

void solve() {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++) {
        e[i].clear();
        ans1[i].clear();
        flag[i] = 0;
        vis[i] = 0;
    }
    ord.clear();

    for (int i = 1; i <= k; i++) {
        int x;
        cin >> x;
        flag[x] = 1;
    }
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }

    int s = 0;
    for (int i = 1; i <= n; i++)
        if (!flag[i]) {
            s = i;
            break;
        }
    if (s == 0) {
        cout << "NO\n";
        return;
    }

    queue<int> q;
    vis[s] = 1;
    q.push(s);
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        ord.push_back(cur);
        for (int v : e[cur]) {
            if (vis[v]) continue;
            vis[v] = 1;
            ans1[cur].push_back(v);
            if (!flag[v]) q.push(v);
        }
    }

    for (int i = 1; i <= n; i++)
        if (!vis[i]) {
            cout << "NO\n";
            return;
        }

    int pc = 0;
    for (int i = 1; i <= n; i++) pc += (int)ans1[i].size();
    cout << "YES\n" << pc << "\n";
    for (int u : ord)
        for (int v : ans1[u]) cout << u << ' ' << v << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

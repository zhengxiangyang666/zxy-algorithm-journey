#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;

int d, n;
string st[MAXN];
int sz[MAXN], mt[MAXN], vis[MAXN], nxt[MAXN];

bool dfs(int v) {
    for (int x = 1; x <= n; ++x) {
        if (vis[x] || sz[x] <= sz[v]) continue;
        int ok = 1;
        for (int j = 0; j < d; ++j)
            if (st[v][j] == '1' && st[x][j] == '0') ok = 0;
        if (!ok) continue;
        vis[x] = 1;
        if (mt[x] == -1 || dfs(mt[x])) {
            mt[x] = v;
            return true;
        }
    }
    return false;
}

void solve() {
    cin >> d >> n;
    for (int i = 1; i <= n; ++i) cin >> st[i];
    sort(st + 1, st + n + 1);
    n = unique(st + 1, st + n + 1) - st - 1;
    for (int i = 1; i <= n; ++i) {
        sz[i] = count(st[i].begin(), st[i].end(), '1');
        mt[i] = -1;
    }
    for (int s = d; s >= 0; --s)
        for (int i = 1; i <= n; ++i)
            if (sz[i] == s) {
                fill(vis + 1, vis + n + 1, 0);
                dfs(i);
            }
    for (int i = 1; i <= n; ++i) nxt[i] = -1;
    for (int x = 1; x <= n; ++x)
        if (mt[x] != -1) nxt[mt[x]] = x;
    vector<string> ops;
    for (int s = 1; s <= n; ++s) {
        if (mt[s] != -1) continue;
        if (!ops.empty()) ops.push_back("R");
        for (int j = 0; j < d; ++j)
            if (st[s][j] == '1') ops.push_back(to_string(j));
        for (int cur = s; nxt[cur] != -1; cur = nxt[cur])
            for (int j = 0; j < d; ++j)
                if (st[nxt[cur]][j] == '1' && st[cur][j] == '0') ops.push_back(to_string(j));
    }
    cout << ops.size() << '\n';
    for (int i = 0; i < (int)ops.size(); ++i) cout << ops[i] << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

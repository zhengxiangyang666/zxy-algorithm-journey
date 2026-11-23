#include <bits/stdc++.h>
using namespace std;
const int MAXN = 5005;
const int MAXM = 20005;
using i64 = long long;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
int matchR[MAXN];
bool mk[MAXN];
vector<vector<vector<int>>> grid;
int a, b, c, bn, cn, mn;
const i64 FULL = (1 << 17) - 1;

int popcnt(i64 x) {
    int cnt = 0;
    while (x) {
        if (x & 1) cnt++;
        x >>= 1;
    }
    return cnt;
}

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

bool dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (mk[v]) continue;
        mk[v] = true;
        if (matchR[v] == -1 || dfs(matchR[v])) {
            matchR[v] = u;
            return true;
        }
    }
    return false;
}

int get(vector<bool>& vis) {
    tot = 0;
    for (int i = 0; i < bn; i++) head[i] = 0;
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++) {
            for (int k = 0; k < c; k++) {
                if (!grid[i][j][k]) continue;
                int q[3] = {i, j, k};
                if (vis[q[mn]]) continue;
                addEdge(q[(mn + 1) % 3], q[(mn + 2) % 3]);
            }
        }
    }
    for (int i = 0; i < cn; i++) matchR[i] = -1;
    int res = 0;
    for (int u = 0; u < bn; u++) {
        fill(mk, mk + cn, false);
        if (dfs(u)) res++;
    }
    return res;
}

void solve() {
    cin >> a >> b >> c;
    int cur = min(min(a, b), c);
    grid.assign(a, vector<vector<int>>(b, vector<int>(c)));
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++) {
            for (int k = 0; k < c; k++) {
                cin >> grid[i][j][k];
            }
        }
    }
    int d[3] = {a, b, c};
    int f;
    if (cur == a) f = a, mn = 0;
    else if (cur == b) f = b, mn = 1;
    else f = c, mn = 2;
    bn = d[(mn + 1) % 3];
    cn = d[(mn + 2) % 3];
    int ans = f;
    for (i64 mask = 0; mask <= (FULL >> (17 - cur)); mask++) {
        vector<bool> vis(17, false);
        for (int bit = 0; bit < cur; bit++) {
            if (mask & (1ll << bit)) vis[bit] = true;
        }
        int cnt = popcnt(mask);
        ans = min(ans, get(vis) + cnt);
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

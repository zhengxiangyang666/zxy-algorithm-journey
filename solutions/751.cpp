#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 110;
const int MAXE = MAXN * MAXN;

int n, m;
int head[MAXN], to[MAXE], nxt[MAXE], w[MAXE], ecnt;
int dp[MAXN][MAXN][2][26];

void addEdge(int u, int v, int c) {
    to[++ecnt] = v;
    w[ecnt] = c;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

void clear_dp() {
    for (int i = 0; i < MAXN; ++i)
        for (int j = 0; j < MAXN; ++j)
            for (int t = 0; t < 2; ++t)
                for (int l = 0; l < 26; ++l)
                    dp[i][j][t][l] = -1;
}

bool dfs(int x, int y, int turn, int last) {
    int &res = dp[x][y][turn][last];
    if (res != -1) return res;

    int cur = (turn == 0 ? x : y);
    int other = (turn == 0 ? y : x);

    for (int e = head[cur]; e; e = nxt[e]) {
        int v = to[e];
        if (w[e] < last) continue;

        int nx = (turn == 0 ? v : x);
        int ny = (turn == 0 ? y : v);
        if (!dfs(nx, ny, turn ^ 1, w[e])) {
            res = 1;
            return true;
        }
    }

    res = 0;
    return false;
}

void solve() {
    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int u, v;
        char c;
        cin >> u >> v >> c;
        addEdge(u, v, c - 'a');
    }

    clear_dp();

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cout << (dfs(i, j, 0, 0) ? 'A' : 'B');
        }
        cout << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

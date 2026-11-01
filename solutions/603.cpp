#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 20002;
const int LIMIT = 16;
const int BIT = 60;

i64 arr[MAXN];
int head[MAXN], nxt[MAXN << 1], to[MAXN << 1];
int cnt;
int deep[MAXN];
int stjump[MAXN][LIMIT];
int power;

i64 bases[MAXN][BIT + 1];
int levels[MAXN][BIT + 1];

void prepare(int n) {
    cnt = 1;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    power = 0;
    while ((1 << power) <= (n >> 1)) ++power;
}

void addEdge(int u, int v) {
    nxt[cnt] = head[u];
    to[cnt] = v;
    head[u] = cnt++;
}

bool insertReplace(i64 curv, int curl, i64* basis, int* level) {
    for (int i = BIT; i >= 0; --i) {
        if ((curv >> i) & 1) {
            if (basis[i] == 0) {
                basis[i] = curv;
                level[i] = curl;
                return true;
            }
            if (curl > level[i]) {
                swap(curv, basis[i]);
                swap(curl, level[i]);
            }
            curv ^= basis[i];
        }
    }
    return false;
}

void dfs(int u, int f) {
    deep[u] = deep[f] + 1;
    stjump[u][0] = f;
    for (int p = 1; p <= power; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int i = 0; i <= BIT; ++i) {
        bases[u][i] = bases[f][i];
        levels[u][i] = levels[f][i];
    }
    insertReplace(arr[u], deep[u], bases[u], levels[u]);
    for (int e = head[u]; e; e = nxt[e]) {
        if (to[e] != f) {
            dfs(to[e], u);
        }
    }
}

int lca(int x, int y) {
    if (deep[x] < deep[y]) swap(x, y);
    for (int p = power; p >= 0; --p) {
        if (deep[stjump[x][p]] >= deep[y]) {
            x = stjump[x][p];
        }
    }
    if (x == y) return x;
    for (int p = power; p >= 0; --p) {
        if (stjump[x][p] != stjump[y][p]) {
            x = stjump[x][p];
            y = stjump[y][p];
        }
    }
    return stjump[x][0];
}

i64 query(int x, int y) {
    int l = lca(x, y);
    i64 basis[BIT + 1] = {0};
    for (int i = BIT; i >= 0; --i) {
        i64 num = bases[x][i];
        if (levels[x][i] >= deep[l] && num != 0) {
            basis[i] = num;
        }
    }
    for (int i = BIT; i >= 0; --i) {
        i64 num = bases[y][i];
        if (levels[y][i] >= deep[l] && num != 0) {
            for (int j = i; j >= 0; --j) {
                if ((num >> j) & 1) {
                    if (basis[j] == 0) {
                        basis[j] = num;
                        break;
                    }
                    num ^= basis[j];
                }
            }
        }
    }
    i64 ans = 0;
    for (int i = BIT; i >= 0; --i) {
        ans = max(ans, ans ^ basis[i]);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    prepare(n);
    for (int i = 1; i <= n; ++i) cin >> arr[i];
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    dfs(1, 0);
    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << query(x, y) << '\n';
    }
    return 0;
}

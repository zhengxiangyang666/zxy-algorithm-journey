#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 50001;
const int MAXM = 200002;
const int BIT = 60;

int head[MAXN], nxt[MAXM], to[MAXM];
i64 weight[MAXM];
int cnt;

i64 basis[BIT + 1];
bool visited[MAXN];
i64 path[MAXN];

void prepare(int n) {
    cnt = 1;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    for (int i = 0; i <= BIT; ++i) basis[i] = 0;
}

void addEdge(int u, int v, i64 w) {
    nxt[cnt] = head[u];
    to[cnt] = v;
    weight[cnt] = w;
    head[u] = cnt++;
}

bool insert(i64 num) {
    for (int i = BIT; i >= 0; --i) {
        if ((num >> i) & 1) {
            if (basis[i] == 0) {
                basis[i] = num;
                return true;
            }
            num ^= basis[i];
        }
    }
    return false;
}

void dfs(int u, int f, i64 p) {
    path[u] = p;
    visited[u] = true;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != f) {
            i64 xr = p ^ weight[e];
            if (visited[v]) {
                insert(xr ^ path[v]);
            } else {
                dfs(v, u, xr);
            }
        }
    }
}

i64 query(i64 init) {
    for (int i = BIT; i >= 0; --i) {
        init = max(init, init ^ basis[i]);
    }
    return init;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    prepare(n);
    for (int i = 1; i <= m; ++i) {
        int u, v;
        i64 w;
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    dfs(1, 0, 0);
    cout << query(path[n]) << '\n';
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 100005;
const int MAXM = 200005;
int head[MAXN], to[MAXM], nxt[MAXM], id[MAXM], tot;
int deg[MAXN];
int col[MAXM];
void add(int u, int v, int eid) {
    to[++tot] = v;
    id[tot] = eid;
    nxt[tot] = head[u];
    head[u] = tot;
}
void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i) head[i] = 0, deg[i] = 0;
    tot = 0;
    for (int i = 0; i < m; ++i) col[i] = 2;
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        add(u, v, i);
        add(v, u, i);
        deg[u]++; deg[v]++;
    }
    int flag = 1, pos = 0;
    for (int i = 0; i < n; ++i) {
        if (deg[i] < n - 1) {
            flag = 0;
            pos = i;
            break;
        }
    }
    if (!flag) {
        for (int e = head[pos]; e; e = nxt[e]) {
            col[id[e]] = 1;
        }
        cout << 2 << endl;
        for (int i = 0; i < m; ++i) {
            cout << (col[i] == 1 ? 1 : 2) << (i == m - 1 ? "" : " ");
        }
        cout << endl;
    } else {
        int root = 1;
        int first = -1;
        for (int e = head[root]; e; e = nxt[e]) {
            col[id[e]] = 1;
            if (first == -1) first = id[e];
        }
        if (first != -1) col[first] = 3;
        cout << 3 << endl;
        for (int i = 0; i < m; ++i) {
            cout << (col[i] == 1 ? 1 : (col[i] == 3 ? 3 : 2)) << (i == m - 1 ? "" : " ");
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

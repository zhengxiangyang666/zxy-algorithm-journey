#include <bits/stdc++.h>
using namespace std;
const int MAXN = 200005;
int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
int col[MAXN];
int n, m;
void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) head[i] = 0, col[i] = -1;
    tot = 0;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    queue<int> q;
    int ans = 0;
    for (int s = 1; s <= n; s++) {
        if (col[s] != -1) continue;
        col[s] = 0;
        q.push(s);
        int c0 = 0, c1 = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (col[u] == 0) c0++;
            else c1++;
            for (int i = head[u]; i; i = nxt[i]) {
                int v = to[i];
                if (col[v] != -1) {
                    if (col[v] == col[u]) {
                        cout << "Impossible\n";
                        return;
                    }
                    else continue;
                }
                q.push(v);
                col[v] = col[u] ^ 1;
            }
        }
        ans += min(c0, c1);
    }
    cout << ans << "\n";
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 INF = 4e18;
const int MAXN = 200005;
int head[MAXN], to[MAXN], nxt[MAXN], ecnt;
void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}
void solve() {
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; i++) head[i] = -1;
    ecnt = 0;
    vector<i64> cost(n + 1), sum(n + 1, 0), ans(n + 1, INF);
    vector<int> in(n + 1, 0);
    vector<char> free_potion(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> cost[i];
    for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        free_potion[x] = 1;
    }
    for (int i = 1; i <= n; i++) {
        int num;
        cin >> num;
        while (num--) {
            int x;
            cin >> x;
            addEdge(x, i);
            in[i]++;
        }
    }
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (free_potion[i]) ans[i] = 0;
        else ans[i] = cost[i];
        if (in[i] == 0) q.push(i);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            sum[v] += ans[u];
            if (--in[v] == 0) {
                ans[v] = min(ans[v], sum[v]);
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        cout << ans[i] << (i == n ? '\n' : ' ');
    }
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

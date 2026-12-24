#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 200005;
const int MAXM = 400005;
const ll INF = (ll)1e18;
int head[MAXN], to[MAXM], nxt[MAXM], tot, w[MAXM];
int cnt[MAXN], a[MAXN];
ll dist[MAXN], ti[MAXN];
int n, m, k;
void add(int u, int v, int val) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
    w[tot] = val;
}
void solve() {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        ti[i] = INF;
        cnt[i] = 0;
        dist[i] = INF;
    }
    for (int i = 1; i <= k; i++) {
        int t, sc;
        cin >> t >> sc;
        for (int j = 1; j <= sc; j++) {
            int p;
            cin >> p;
            if (t < ti[p]) ti[p] = t;
        }
    }
    for (int i = 1; i <= m; i++) {
        int u, v, val;
        cin >> u >> v >> val;
        add(u, v, val);
    }
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> q;
    for (int i = 1; i <= n; i++) {
        if (ti[i] != INF) q.push({ti[i], i});
        if (a[i] == 0) q.push({0LL, i});
    }
    while (!q.empty()) {
        auto [d, u] = q.top();
        q.pop();
        if (dist[u] != INF) continue;
        if (d !=ti[u] && ++cnt[u] < a[u]) continue;
        dist[u] = d;
        for (int i = head[u]; i; i = nxt[i]) q.push({d + w[i], to[i]});
    }
    for (int i = 1; i <= n; i++) cout << (dist[i] == INF ? -1 : dist[i]) << " \n"[i == n];
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

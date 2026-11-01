#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 805;
const int MAXM = 6005;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
i64 edgeCost[MAXM];
i64 a[MAXN];    
int n, m, p;

struct Node {
    int cnt, money, mx, id;
   
    bool operator < (const Node& other) const {
        if (cnt != other.cnt) return cnt > other.cnt;
        return money < other.money;
    }
};

void addEdge(int u, int v, i64 c) {
    to[++tot] = v;
    edgeCost[tot] = c;
    nxt[tot] = head[u];
    head[u] = tot;
}

int dijkstra() {
    bool vis[MAXN][MAXN] = {false};
    priority_queue<Node> pq;
    pq.push({0, p, 1, 1});  // cnt=0, mo id=1

    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();
        int u = cur.id;
        int mx = cur.mx;
        i64 cnt = cur.cnt;
        i64 money = cur.money;

        if (vis[u][mx]) continue;
        vis[u][mx] = true;

        if (u == n) return cnt;

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            i64 cost = edgeCost[e];

            int newMx = (a[v] > a[mx]) ? v : mx;  // 更新路径最大收入城市

            i64 add = 0;
            if (money < cost) {
                i64 need = cost - money;
                add = (need + a[mx] - 1) / a[mx];  // 向上取整
            }
            i64 newMoney = money + add * a[mx] - cost;
            i64 newCnt = cnt + add;

            if (!vis[v][newMx]) {
                pq.push({newCnt, newMoney, newMx, v});
            }
        }
    }
    return -1;
}

void solve() {
    cin >> n >> m >> p;
    tot = 0;
    memset(head, 0, sizeof(head));
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= m; ++i) {
        int u, v;
        i64 c;
        cin >> u >> v >> c;
        addEdge(u, v, c);
        addEdge(v, u, c);
    }
    cout << dijkstra() << '\n';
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

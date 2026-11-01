#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXM = 200005;
const i64 INF = (i64)4e18;

int n, m;
i64 C, t;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
i64 w[MAXM];

i64 distCnt[MAXN], distRem[MAXN];

void addEdge(int u, int v, i64 cost) {
    to[++tot] = v;
    w[tot] = cost;
    nxt[tot] = head[u];
    head[u] = tot;
}

struct Node {
    int cnt;
    i64 rem;
    int id;
};

struct Cmp {
    bool operator()(const Node& a, const Node& b) const {
        if (a.cnt != b.cnt) return a.cnt > b.cnt;  // 背包数小的优先
        return a.rem < b.rem;                      // 剩余容量大的优先
    }
};

void dijkstra() {
    for (int i = 1; i <= n; ++i) {
        distCnt[i] = INF;
        distRem[i] = -1;
    }
    priority_queue<Node, vector<Node>, Cmp> pq;

    distCnt[t] = 1;          // 初始就有一个背包
    distRem[t] = C;
    pq.push({1, C, (int)t});

    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();

        int u = cur.id;
        if (cur.cnt != distCnt[u] || cur.rem != distRem[u]) continue;

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            i64 weight = w[e];
            if (weight > C) continue;

            int newCnt;
            i64 newRem;
            if (weight <= cur.rem) {
                newCnt = cur.cnt;
                newRem = cur.rem - weight;
            } else {
                newCnt = cur.cnt + 1;
                newRem = C - weight;
            }

            if (newCnt < distCnt[v] || (newCnt == distCnt[v] && newRem > distRem[v])) {
                distCnt[v] = newCnt;
                distRem[v] = newRem;
                pq.push({newCnt, newRem, v});
            }
        }
    }
}

void solve() {
    cin >> n >> m >> C >> t;

    tot = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;

    for (int i = 1; i <= m; ++i) {
        int u, v;
        i64 weight;
        cin >> u >> v >> weight;
        addEdge(u, v, weight);
        addEdge(v, u, weight);
    }

    dijkstra();

    for (int i = 1; i <= n; ++i) {
        if (distCnt[i] == INF) cout << -1;
        else cout << distCnt[i];
        if (i < n) cout << ' ';
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

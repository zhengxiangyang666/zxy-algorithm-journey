#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 100005;
const int MAXM = MAXN << 1;
int n;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
bool removed[MAXN];
int dist[MAXN], before[MAXN];
struct Node {
    int d, u, v;
    bool operator<(const Node& other) const {
        if (d != other.d) return d < other.d;
        if (u != other.u) return u < other.u;
        return v < other.v;
    }
};
void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
void dfs(int u, int fa) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa || removed[v]) continue;
        dist[v] = dist[u] + 1;
        before[v] = u;
        dfs(v, u);
    }
}

Node getDiameter(int start) {
    fill(dist, dist + n + 1, -1);
    fill(before, before + n + 1, 0);
    dist[start] = 0;
    dfs(start, 0);
    int u = start;
    for (int i = 1; i <= n; ++i) {
        if (!removed[i] && dist[i] > dist[u]) u = i;
    }

    fill(dist, dist + n + 1, -1);
    fill(before, before + n + 1, 0);
    dist[u] = 0;
    dfs(u, 0);
    int v = u;
    for (int i = 1; i <= n; ++i) {
        if (!removed[i] && dist[i] > dist[v]) v = i;
    }

    int d = dist[v] + 1;
    if (u < v) swap(u, v);
    return { d, u, v };
}

void solve() {
    cin >> n;
    tot = 0;
    fill(head, head + n + 1, 0);
    fill(removed, removed + n + 1, false);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    priority_queue<Node> pq;
    pq.push(getDiameter(1));

    vector<int> ans;
    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();

        if (removed[cur.u] || removed[cur.v]) continue;

        ans.push_back(cur.d);
        ans.push_back(cur.u);
        ans.push_back(cur.v);

        fill(dist, dist + n + 1, -1);
        fill(before, before + n + 1, 0);
        queue<int> q;
        q.push(cur.u);
        dist[cur.u] = 0;
        before[cur.u] = 0;
        while (!q.empty()) {
            int x = q.front(); q.pop();
            if (x == cur.v) break;
            for (int e = head[x]; e; e = nxt[e]) {
                int y = to[e];
                if (removed[y] || dist[y] != -1) continue;
                dist[y] = dist[x] + 1;
                before[y] = x;
                q.push(y);
            }
        }
        int curNode = cur.v;
        while (curNode != cur.u) {
            removed[curNode] = true;
            for (int e = head[curNode]; e; e = nxt[e]) {
                int nb = to[e];
                if (!removed[nb]) {
                    pq.push(getDiameter(nb));
                }
            }
            curNode = before[curNode];
        }
        removed[cur.u] = true;
        for (int e = head[cur.u]; e; e = nxt[e]) {
            int nb = to[e];
            if (!removed[nb]) {
                pq.push(getDiameter(nb));
            }
        }
    }

    for (int i = 0; i < (int)ans.size(); ++i) {
        cout << ans[i] << (i + 1 == (int)ans.size() ? '\n' : ' ');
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

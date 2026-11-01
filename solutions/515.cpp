#include <bits/stdc++.h>
using namespace std;
const int MAXN = 2005
int father[MAXN];
int sz[MAXN];
int n;
void build() {
    for (int i = 0; i <= n; i++) {
        father[i] = i;
        sz[i] = 1;
    }
}
int find(int i) {
    if (father[i] != i) {
        father[i] = find(father[i]);
    }
    return father[i];
}
void unionSet(int x, int y) {
    int fx = find(x);
    int fy = find(y);
    if (fx != fy) {
        if (sz[fx] >= sz[fy]) {
            sz[fx] += sz[fy];
            father[fy] = fx;
        } else {
            sz[fy] += sz[fx];
            father[fx] = fy;
        }
    }

int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], edgeCnt;
void addEdge(int u, int v) {
    to[edgeCnt] = v;
    nxt[edgeCnt] = head[u];
    head[u] = edgeCnt++;
}
void solve() {
    cin >> n;
    build();
    for (int i = 0; i < n; i++) head[i] = -1;
    edgeCnt = 0;
    vector<vector<int>> reach(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> reach[i][j];
    for (int i = 0; i < n; ++i) {
        if (!reach[i][i]) {
            cout << "NO\n";
            return;
        }
   
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (reach[i][j] && reach[j][i]) {
                cout << "NO\n";
                return;
            }
        }
    }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (reach[i][j]) {
                for (int k = 0; k < n; ++k) {
                    if (reach[j][k] && !reach[i][k]) {
                        cout << "NO\n";
                        return;
                    }
                }
            }
        }
    }
    vector<pair<int, int>> edges;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i == j || !reach[i][j]) continue;
            bool hasMiddle = false;
            for (int k = 0; k < n; ++k) {
                if (k == i || k == j) continue;
                if (reach[i][k] && reach[k][j]) {
                    hasMiddle = true;
                    break;
                }
            }
            if (!hasMiddle) edges.push_back({i, j});
        }
    }
    if ((int)edges.size() != n - 1) {
        cout << "NO\n";
        return;
    
    vector<int> indeg(n, 0);
    for (auto &e : edges) {
        int u = e.first, v = e.second;
        addEdge(u, v);
        indeg[v]++;
    }
    queue<int> q;
    for (int i = 0; i < n; ++i)
        if (indeg[i] == 0) q.push(i);
    int visited = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        visited++;
        for (int i = head[u]; i != -1; i = nxt[i]) {
            int v = to[i];
            indeg[v]--;
            if (indeg[v] == 0) q.push(v);
        }
    }
    if (visited != n) {
        cout << "NO\n";
        return;
    }
    for (auto &e : edges) {
        unionSet(e.first, e.second);
    
    int root = find(0);
    for (int i = 1; i < n; ++i) {
        if (find(i) != root) {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
    for (auto &e : edges) {
        cout << e.first + 1 << ' ' << e.second + 1 << '\n';
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

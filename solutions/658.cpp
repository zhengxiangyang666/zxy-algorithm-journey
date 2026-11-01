#include <bits/stdc++.h>
using namespace std;

const int N = 2005;  // 小数据范围

int n;
int a[N];
vector<int> g[N];
int pre[N], dis[N];

int gcd(int x, int y) {
    return y ? gcd(y, x % y) : x;
}

void bfs(int s, int t) {
    memset(dis, -1, sizeof(dis));
    memset(pre, -1, sizeof(pre));
    queue<int> q;
    dis[s] = 0;
    q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == t) break;
        for (int v : g[u]) {
            if (dis[v] == -1) {
                dis[v] = dis[u] + 1;
                pre[v] = u;
                q.push(v);
            }
        }
    }
    if (dis[t] == -1) {
        cout << -1 << '\n';
        return;
    }
    cout << dis[t] << '\n';
    vector<int> path;
    for (int v = t; v != -1; v = pre[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    for (int v : path) cout << v << ' ';
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // 暴力建图 O(n^2)
    for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            if (gcd(a[i], a[j]) > 1) {
                g[i].push_back(j);
                g[j].push_back(i);
            }
        }
    }

    int s, t;
    cin >> s >> t;
    bfs(s, t);

    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXV = 1000005;
const int INF = 0x3f3f3f3f;

int n;
int a[MAXN];
vector<pair<int, int>> g[MAXN + MAXV];
int dis[MAXN + MAXV], pre[MAXN + MAXV];
int node_cnt;

void bfs01(int s, int t) {
    for (int i = 1; i <= node_cnt; ++i) {
        dis[i] = INF;
        pre[i] = -1;
    }
    deque<int> dq;
    dis[s] = 0;
    dq.push_front(s);
    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        if (u == t) break;
        for (int i = 0; i < (int)g[u].size(); ++i) {
            int v = g[u][i].first;
            int w = g[u][i].second;
            if (dis[v] > dis[u] + w) {
                dis[v] = dis[u] + w;
                pre[v] = u;
                if (w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    int s, t;
    cin >> s >> t;
    node_cnt = n;
    unordered_map<int, int> id; 

    for (int i = 1; i <= n; ++i) {
        int x = a[i];
        for (int p = 2; p * p <= x; ++p) {
            if (x % p == 0) {
                while (x % p == 0) x /= p;
                if (!id.count(p)) id[p] = ++node_cnt;
                int pid = id[p];
                g[i].push_back({ pid, 1 });
                g[pid].push_back({ i, 0 });
            }
        }
        if (x > 1) {
            if (!id.count(x)) id[x] = ++node_cnt;
            int pid = id[x];
            g[i].push_back({ pid, 1 });
            g[pid].push_back({ i, 0 });
        }
    }
    if (s == t) {
        cout << 0 << endl << s << endl;
        return;
    }
    bfs01(s, t);
    if (dis[t] == INF) {
        cout << -1 << endl;
        return;
    }
    cout << dis[t] << endl;
    vector<int> path;
    for (int v = t; v != -1; v = pre[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    for (int i = 0; i < (int)path.size(); ++i) {
        if (path[i] <= n) cout << path[i] << ' ';
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

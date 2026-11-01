#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
int father[MAXN], sz[MAXN];
int T, n, a[MAXN], degree[MAXN];

void build() {
    for (int i = 0; i <= n; i++) {
        father[i] = i;
        sz[i] = 1;
    }
}

int find(int x) {
    return father[x] == x ? x : father[x] = find(father[x]);
}

void unionSet(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx != fy) {
        if (sz[fx] < sz[fy]) swap(fx, fy);
        father[fy] = fx;
        sz[fx] += sz[fy];
    }
}

void solve() {
    cin >> n;
    build();
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        degree[i] = 0;
    }

    map<pair<int, int>, bool> vis;
    for (int i = 1; i <= n; i++) {
        int u = i, v = a[i];
        if (!vis[{u, v}] && !vis[{v, u}]) {
            vis[{u, v}] = vis[{v, u}] = true;
            degree[u]++;
            degree[v]++;
            unionSet(u, v);
        }
    }

    set<int> st;
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        st.insert(find(i));
        if (degree[i] == 1) cnt++;
    }

    int blocks = st.size();
    int minAns;
    if (cnt == 0) {
        minAns = blocks;
    } else {
        minAns = min(blocks, blocks - cnt / 2 + 1);
    }
    int maxAns = blocks;
    cout << minAns << ' ' << maxAns << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
int father[MAXN], siz[MAXN], edgeCnt[MAXN];
int T, n, a[MAXN];
void build() {
    for (int i = 0; i <= n; i++) {
        father[i] = i;
        siz[i] = 1;
        edgeCnt[i] = 0;
    }
}
int find(int x) {
    return father[x] == x ? x : father[x] = find(father[x]);
}
void unionSet(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx != fy) {
        if (siz[fx] < siz[fy]) swap(fx, fy);
        father[fy] = fx;
        siz[fx] += siz[fy];
        edgeCnt[fx] += edgeCnt[fy] + 1;
    } else {
        edgeCnt[fx]++;
    }
}
void solve() {
    cin >> n;
    build();
    for (int i = 1; i <= n; i++) cin >> a[i];
    map<pair<int,int>, bool> vis;
    for (int i = 1; i <= n; i++) {
        int u = i, v = a[i];
        if (u == v) continue;
        if (!vis[{u, v}] && !vis[{v, u}]) {
            vis[{u, v}] = vis[{v, u}] = true;
            unionSet(u, v);
        }
    }
    set<int> roots;
    int chains = 0;
    for (int i = 1; i <= n; i++) {
        int r = find(i);
        roots.insert(r);
    }
    for (int r : roots) {
        if (edgeCnt[r] == siz[r] - 1) chains++;
    }
    int blocks = (int)roots.size();
    int minAns = (chains == 0 ? blocks : blocks - chains + 1);
    int maxAns = blocks;
    cout << minAns << ' ' << maxAns << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> T;
    while (T--) solve();
    return 0;
}

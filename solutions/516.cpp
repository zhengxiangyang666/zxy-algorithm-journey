#include <bits/stdc++.h>
using namespace std;
const int MAXN = 5005;
int n, ans;
int sz[MAXN], f[MAXN];
int head[MAXN], to[MAXN], nxt[MAXN], edgeCnt;
void addEdge(int u, int v) {
    to[edgeCnt] = v;
    nxt[edgeCnt] = head[u];
    head[u] = edgeCnt++;
}
void dfs(int u) {
    sz[u] = 1;
    vector<int> child;
    for (int i = head[u]; i != -1; i = nxt[i]) {
        int v = to[i];
        dfs(v);
        sz[u] += sz[v];
        child.push_back(sz[v]);
    }
    if (child.empty()) return;
    memset(f, 0, sizeof(f));
    f[0] = 1;
    int sum = 0;
    for (int s : child) {
        sum += s;
        for (int j = sum; j >= s; --j) {
            if (f[j - s]) f[j] = 1;
        }
    }
    int best = 0;
    for (int L = 0; L <= sum; ++L) {
        if (f[L]) best = max(best, L * (sum - L));
    }
    ans += best;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    memset(head, -1, sizeof(head));
    edgeCnt = 0;
    for (int i = 2; i <= n; ++i) {
        int v;
        cin >> v;
        addEdge(v, i);
    }
    dfs(1);
    cout << ans << '\n';
    return 0;
}

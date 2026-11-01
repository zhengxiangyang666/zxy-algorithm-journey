#include<bits/stdc++.h>
using namespace std;

const int N = 100005;

int head[N], to[N*2], nxt[N*2], tot;
int deg[N];
int n, cnt[4];
char c[N];

void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int f) {
    if (u != 1 && deg[u] == 1) {
        if (c[u] == '0') cnt[0]++;
        else if (c[u] == '1') cnt[1]++;
        else if (c[u] == '?') cnt[2]++;
    } else if (u != 1 && c[u] == '?') {
        cnt[3]++;
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs(v, u);
    }
}

void solve() {
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; i++) head[i] = deg[i] = 0;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        add(x, y);
        add(y, x);
        deg[x]++;
        deg[y]++;
    }
    for (int i = 1; i <= n; i++) cin >> c[i];
    cnt[0] = cnt[1] = cnt[2] = cnt[3] = 0;
    dfs(1, 0);
    if (c[1] == '?') {
        if (cnt[0] == cnt[1])
            cout << max(cnt[0], cnt[1]) + (cnt[2] + (cnt[3] & 1)) / 2 << "\n";
        else
            cout << max(cnt[0], cnt[1]) + cnt[2] / 2 << "\n";
    } else {
        cout << cnt[1 - (c[1] - '0')] + (cnt[2] + 1) / 2 << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

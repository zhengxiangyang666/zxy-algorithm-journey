#include <bits/stdc++.h>
using namespace std;

const int N = 2005;

int n, c[N], ans[N], siz[N];
bool used[N];

int head[N], to[N << 1], nxt[N << 1], tot;

void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

int get(int k) {
    int tot = 0, i;
    for (i = 1; i <= n; ++i) {
        if (!used[i]) {
            ++tot;
            if (tot == k) break;
        }
    }
    used[i] = true;
    return i;
}

bool dfs(int u, int f) {
    ans[u] = get(c[u] + 1);
    siz[u] = 1;
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == f) continue;
        if (!dfs(v, u)) return false;
        siz[u] += siz[v];
    }
    if (siz[u] <= c[u]) {
        return false;
    }
    return true;
}

void solve() {
    cin >> n;
    int root = -1;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    tot = 0;

    for (int i = 1; i <= n; ++i) {
        int fa;
        cin >> fa >> c[i];
        if (fa == 0) root = i;
        else {
            add(fa, i);
            add(i, fa);
        }
    }

    if (dfs(root, 0)) {
        cout << "Yes" << endl;
        for (int i = 1; i <= n; ++i) cout << ans[i] << " ";
        cout << endl;
    } else {
        cout << "No" << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

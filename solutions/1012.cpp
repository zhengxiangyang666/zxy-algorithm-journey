#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;

int n, u, v;
int p[MAXN], a[MAXN], fa[MAXN];
vector<int> g[MAXN];

int findRoot(int x) {
    if (fa[x] == x) return x;
    return fa[x] = findRoot(fa[x]);
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        g[i].clear();
        fa[i] = 0;
        a[i] = 0;
        cin >> p[i];
    }
    for (int i = 1; i < n; ++i) {
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    for (int i = n; i >= 1; --i) {
        int now = p[i];
        fa[now] = now;
        for (int x : g[now]) {
            if (fa[x]) {
                int rt = findRoot(x);
                a[rt] = now;
                fa[rt] = now;
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << a[i] << " ";
    }
    cout << endl;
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

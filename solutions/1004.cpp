#include <bits/stdc++.h>
using namespace std;
typedef long long i64;

const int MAXN = 200005;

int n, m, d, L;
int p[MAXN], c[MAXN];
bool alive[MAXN];
vector<int> bv[MAXN];
int mt[MAXN], vis[MAXN];

bool dfs(int v) {
    for (int i = 0; i < (int)bv[v].size(); ++i) {
        int x = bv[v][i];
        if (!alive[x]) continue;
        int s = c[x];
        if (vis[s]) continue;
        vis[s] = 1;
        if (mt[s] == -1 || dfs(mt[s])) {
            mt[s] = v;
            return true;
        }
    }
    return false;
}

void solve() {
    cin >> n >> m >> d;
    for (int i = 1; i <= n; ++i) cin >> p[i];
    for (int i = 1; i <= n; ++i) cin >> c[i];

    L = min(n, m);
    for (int i = 1; i <= n; ++i) {
        alive[i] = true;
        if (p[i] <= L) bv[p[i]].push_back(i);
    }

    for (int day = 1; day <= d; ++day) {
        int x;
        cin >> x;
        alive[x] = false;
        for (int s = 0; s <= m; ++s) mt[s] = -1;
        int ans = 0;
        for (; ans <= L; ++ans) {
            for (int s = 0; s <= m; ++s) vis[s] = 0;
            if (!dfs(ans)) break;
        }
        cout << ans << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

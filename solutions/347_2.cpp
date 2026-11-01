#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 400005;

vector<int> g[MAXN];
int deg[MAXN], _deg[MAXN], dp[MAXN], mmp[MAXN];
int idx, mx;
map<int, int> mp;

void solve() {
    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= idx; ++i) {
        g[i].clear();
        deg[i] = _deg[i] = dp[i] = mmp[i] = 0;
    }
    mp.clear();
    idx = mx = 0;

    for (int i = 1; i <= n; ++i) {
        int k;
        cin >> k;
        unordered_map<int, int> vis;
        for (int j = 1; j <= k; ++j) {
            int x;
            cin >> x;
            vis[x] = 1;
        }

        int mex1 = 0;
        while (vis[mex1]) ++mex1;
        int mex2 = mex1 + 1;
        while (vis[mex2]) ++mex2;

        mx = max(mx, mex1);

        if (!mp.count(mex1)) mp[mex1] = ++idx;
        if (!mp.count(mex2)) mp[mex2] = ++idx;
        int u = mp[mex1], v = mp[mex2];

        g[v].push_back(u);
        deg[u]++;
        _deg[u] = deg[u];
        mmp[u] = mex1;
        mmp[v] = mex2;
    }

    queue<int> q;
    for (int i = 1; i <= idx; ++i) {
        if (deg[i] == 0) q.push(i);
        dp[i] = mmp[i];
    }

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) {
            dp[v] = max(dp[v], dp[u]);
            if (--deg[v] == 0) q.push(v);
        }
    }

    for (int i = 1; i <= idx; ++i) {
        if (_deg[i] > 1) mx = max(mx, dp[i]);
    }

    i64 sum = 0;
    int cnt1 = min(m, mx) + 1;
    int cnt2 = max(0, m - mx);
    i64 sum2 = 1LL * (mx + 1 + mx + cnt2) * cnt2 / 2;

    for (int i = 1; i <= idx; ++i) {
        if (mmp[i] > m) continue;
        if (mmp[i] <= mx) cnt1--;
        else sum2 -= mmp[i];
        sum += max(mx, dp[i]);
    }

    sum += 1LL * cnt1 * mx + sum2;          
    cout << sum << endl;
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

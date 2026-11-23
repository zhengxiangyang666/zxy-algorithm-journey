#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n;
int a[MAXN];
bool vis[MAXN];
vector<int> g[MAXN];
int ans;

void dfs(int x) {
    if (!vis[x]) return;
    vis[x] = false;
    if (ans) return;
    if (x == n + 1) {
        ans = 1;
        return;
    }
    if (x + a[x] + 1 <= n + 1 && vis[x + a[x] + 1]) {
        dfs(x + a[x] + 1);
    }
    for (int v : g[x]) {
        if (vis[v + 1]) {
            dfs(v + 1);
        }
    }
}

void solve() {
    cin >> n;
    ans = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        g[i].clear();
        vis[i] = true;
    }
    vis[n + 1] = true;
    for (int i = n; i > 1; --i) {
        if (i - a[i] > 0) {
            g[i - a[i]].push_back(i);
        }
    }
    dfs(1);
    cout << (ans ? "YES" : "NO") << endl;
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

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<bool> dp(n + 1, false);
    dp[0] = true;

    for (int i = 1; i <= n; ++i) {
        if (i + a[i] <= n) dp[i + a[i]] = dp[i + a[i]] || dp[i - 1];
        if (i - a[i] - 1 >= 0) dp[i] = dp[i] || dp[i - a[i] - 1];
    }

    cout << (dp[n] ? "YES" : "NO") << endl;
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

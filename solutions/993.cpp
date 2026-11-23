#include <bits/stdc++.h>
using namespace std;
const int MAXN = 255;
int a[MAXN][MAXN], matchR[MAXN];
bool vis[MAXN];
int n, m, k;

bool dfs(int u, int x) {
    for (int v = 0; v < m; ++v) {
        if (a[u][v] > x || vis[v]) continue;
        vis[v] = true;
        if (matchR[v] == -1 || dfs(matchR[v], x)) { matchR[v] = u; return true; }
    }
    return false;
}

bool check(int x) {
    fill(matchR, matchR + m, -1);
    int cnt = 0;
    for (int u = 0; u < n; ++u) {
        fill(vis, vis + m, false);
        if (dfs(u, x)) ++cnt;
    }
    return cnt >= n - k + 1;
}

void solve() {
    cin >> n >> m >> k;
    int mx = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) { cin >> a[i][j]; mx = max(mx, a[i][j]); }
    int l = 0, r = mx, ans = -1;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) { ans = mid; r = mid - 1; }
        else l = mid + 1;
    }
    cout << ans << '\n';
}

int main() { ios::sync_with_stdio(false); cin.tie(nullptr); solve(); return 0; }

#include <bits/stdc++.h>
using namespace std;
const int MAXN = 505;
int a[MAXN][MAXN], matchR[MAXN], val[MAXN];
bool vis[MAXN];
int n, m;

bool dfs(int u, int x) {
    for (int v = 0; v < m; ++v) {
        if (u == v || val[v] >= x || !a[u][v] || vis[v]) continue;
        vis[v] = true;
        if (matchR[v] == -1 || dfs(matchR[v], x)) { matchR[v] = u; return true; }
    }
    return false;
}

bool check(int x) {
    fill(matchR, matchR + m, -1);
    int cnt = 0, num = 0;
    for (int u = 0; u < m; ++u) {
        if (val[u] >= x) continue;
        ++num;
        fill(vis, vis + m, false);
        if (dfs(u, x)) ++cnt;
    }
    return num - cnt <= n + 1;
}

void solve() {
    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int k;
        cin >> val[i] >> k;
        for (int j = 0; j < k; ++j) {
            int x;
            cin >> x;
            a[i][x - 1] = 1;
        }
    }
    for (int kk = 0; kk < m; ++kk)
        for (int i = 0; i < m; ++i)
            if (a[i][kk])
                for (int j = 0; j < m; ++j)
                    a[i][j] |= a[kk][j];
    int mn = val[0], mx = val[0];
    for (int i = 1; i < m; ++i) {
        mn = min(mn, val[i]);
        mx = max(mx, val[i]);
    }
    int l = mn, r = mx, ans = mn;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) { ans = mid; l = mid + 1; }
        else r = mid - 1;
    }
    cout << ans << '\n';
}

int main() { ios::sync_with_stdio(false); cin.tie(nullptr); solve(); return 0; }

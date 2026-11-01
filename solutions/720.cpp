#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 400005;

int n, k;
vector<int> child[MAXN];
int fa[MAXN], dep[MAXN];
int limit, cut_cnt;

void dfs(int u) {
    dep[u] = 1;
    for (int v : child[u]) {
        dfs(v);
        dep[u] = max(dep[u], dep[v] + 1);
    }
    if (u != 1 && fa[u] != 1 && dep[u] == limit) {
        dep[u] = 0;
        ++cut_cnt;
    }
}

bool check(int mid) {
    limit = mid;
    cut_cnt = 0;
    dfs(1);
    return cut_cnt <= k && dep[1] <= mid;
}

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) child[i].clear();
    for (int i = 2; i <= n; ++i) {
        cin >> fa[i];
        child[fa[i]].push_back(i);
    }
    int l = 1, r = n, ans = n;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    cout << ans - 1 << endl;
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

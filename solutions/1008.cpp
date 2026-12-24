#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1023;
int n, d;
vector<string> ans, st;
int mt[MAXN], vis[MAXN], sz[MAXN], nxt[MAXN];
bitset<MAXN> a[MAXN];

bool check(int u, int v) {
    return (a[u] & ~a[v]) == 0;
}

bool dfs(int u) {
    for (int v = 1; v <= n; ++v) {
        if (vis[v] || sz[v] <= sz[u]) continue;
        if (!check(u, v)) continue;
        vis[v] = 1;
        if (!mt[v] || dfs(mt[v])) {
            mt[v] = u;
            return true;
        }
    }
    return false;
}

void solve() {
    cin >> d >> n;
    st.assign(n + 1, "");
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < d; ++j) {
            char c;
            cin >> c;
            st[i] += c;
        }
    sort(st.begin() + 1, st.end());
    n = unique(st.begin() + 1, st.end()) - st.begin() - 1;
    for (int i = 1; i <= n; ++i) {
        a[i].reset();
        for (int j = 0; j < d; ++j) a[i][j + 1] = st[i][j] - '0';
        sz[i] = a[i].count();
    }
    memset(mt, 0, sizeof mt);
    memset(nxt, 0, sizeof nxt);
    for (int s = d; s >= 0; --s)
        for (int i = 1; i <= n; ++i)
            if (sz[i] == s) {
                memset(vis, 0, sizeof vis);
                dfs(i);
            }
    for (int x = 1; x <= n; ++x)
        if (mt[x]) nxt[mt[x]] = x;
    ans.clear();
    for (int s = 1; s <= n; ++s) {
        if (mt[s]) continue;
        if (!ans.empty()) ans.push_back("R");
        for (int j = 0; j < d; ++j)
            if (a[s][j + 1]) ans.push_back(to_string(j));
        for (int cur = s; nxt[cur]; cur = nxt[cur])
            for (int j = 0; j < d; ++j)
                if (a[nxt[cur]][j + 1] && !a[cur][j + 1]) ans.push_back(to_string(j));
    }
    cout << ans.size() << '\n';
    for (int i = 0; i < (int)ans.size(); ++i) cout << ans[i] << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

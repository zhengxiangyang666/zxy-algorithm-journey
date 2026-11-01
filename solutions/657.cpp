#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
int f[MAXN], c[MAXN];
int dfs(int x, int id) {
    c[x] = id;
    if (!c[f[x]]) return dfs(f[x], id) + 1;
    else return 0;
}
void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> f[i];
    for (int i = 1; i <= n; ++i) c[i] = 0;

    int ans = 0, id = 0;
    for (int i = 1; i <= n; ++i) {
        if (!c[i]) ans += dfs(i, ++id);
    }

    bool flag = false;
    for (int i = 1; i < n; ++i) {
        if (c[i] == c[i + 1]) {
            cout << ans - 1 << '\n';
            flag = true;
            break;
        }
    }
    if (!flag) cout << ans + 1 << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
void solve() {
    int n, m;
    string s;
    cin >> n >> m >> s;
    vector<int> l(n + 2), r(n + 2);
    s = " " + s;
    int pos = 0;
    for (int i = 1; i <= n; i++) {
        if (s[i] == '0') pos = i;
        l[i] = pos;
    }
    pos = n + 1;
    for (int i = n; i >= 1; i--) {
        if (s[i] == '1') pos = i;
        r[i] = pos;
    }
    map<pair<int, int>, bool> vis;
    int ans = 0;
    for (int i = 1; i <= m; i++) {
        int a, b;
        cin >> a >> b;
        a = r[a];
        b = l[b];
        if (a > b) a = b = 1;
        if (!vis[{a, b}]) {
            vis[{a, b}] = true;
            ans++;
        }
    }
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

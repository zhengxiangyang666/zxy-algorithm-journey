#include <bits/stdc++.h>
using namespace std;
void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1), pre(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pre[i] = pre[i - 1] ^ a[i];
    }
    bool vis[256]={};
    for (int i = 0; i <= n; i++) vis[pre[i]] = true;
    int ans = 0;
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j < 256; j++) {
            if (vis[j]) ans = max(ans, pre[i] ^ j);
        }
    }
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

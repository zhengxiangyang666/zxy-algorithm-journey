#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int n, k;
string a, b;
vector<char> chars;
bool vis[26];
i64 ans;
void dfs(int i, int cnt) {
    if (cnt > k) return;
    if (i == chars.size()) {
        i64 cur = 0;
        int len = 0;
        for (int j = 0; j < n; ++j) {
            if (a[j] == b[j] || vis[a[j] - 'a']) {
                ++len;
            }
            else {
                cur += 1LL * len * (len + 1) / 2;
                len = 0;
            }
        }
        cur += 1LL * len * (len + 1) / 2;
        ans = max(ans, cur);
        return;
    }
    dfs(i + 1, cnt);
    char c = chars[i];
    vis[c - 'a'] = true;
    dfs(i + 1, cnt + 1);
    vis[c - 'a'] = false;
}
void solve() {
    cin >> n >> k;
    cin >> a >> b;
    chars.clear();
    bool exist[26] = {};
    for (int i = 0; i < n; ++i) {
        int id = a[i] - 'a';
        if (!exist[id]) {
            exist[id] = true;
            chars.push_back(a[i]);
        }
    }
    ans = 0;
    memset(vis, false, sizeof(vis));
    dfs(0, 0);
    cout << ans <<endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

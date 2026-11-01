#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int N = 1000005;
map<int, int> mp[N];
vector<pair<int, int>> e[N];
int n, L, R;
int dfs(int l, int r) {
    if (mp[l][r]) return mp[l][r];
    int x = mp[l][r] = ++n;
    if (l == 1) { e[1].push_back({x, 1}); ++l; }
    int l0 = (l & 1) ? ((l + 1) >> 1) : (l >> 1);
    int r0 = (r & 1) ? ((r - 1) >> 1) : (r >> 1);
    int l1 = (l & 1) ? (l >> 1) : ((l + 1) >> 1);
    int r1 = (r & 1) ? (r >> 1) : ((r - 1) >> 1);
    if (l0 <= r0) e[dfs(l0, r0)].push_back({x, 0});
    if (l1 <= r1) e[dfs(l1, r1)].push_back({x, 1});
    return x;
}
void solve() {
    cin >> L >> R;
    n = 1; mp[0][0] = 1; dfs(L, R);
    cout << n << '\n';
    for (int i = 1; i <= n; ++i) {
        cout << e[i].size();
        for (auto &p : e[i]) cout << ' ' << p.first << ' ' << p.second;
        cout << '\n';
    }
}
int main() { ios::sync_with_stdio(0); cin.tie(0); solve(); return 0; }

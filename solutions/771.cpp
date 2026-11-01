#include <bits/stdc++.h>
using namespace std;
using u64 = unsigned long long;

u64 x, y;
unordered_map<u64, bool> memo;

u64 rev(u64 now) {
    u64 res = 0;
    while (now) {
        res = (res << 1) | (now & 1);
        now >>= 1;
    }
    return res;
}

bool dfs(u64 cur) {
    if (cur > 1e18) return false;
    auto it = memo.find(cur);
    if (it != memo.end()) return it->second;

    if (cur == y) return memo[cur] = true;
    if (cur > y * 2) return memo[cur] = false;

    bool ans = dfs(rev(cur)) || dfs(rev((cur << 1) | 1));
    return memo[cur] = ans;
}

void solve() {
    cin >> x >> y;
    memo.clear();
    bool ok = dfs(x);
    cout << (ok ? "YES" : "NO") << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

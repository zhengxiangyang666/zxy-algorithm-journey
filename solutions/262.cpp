#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll n, m;
        cin >> n >> m;
        if (m < n || m > n * (n + 1) / 2) {
            cout << "-1\n";
            continue;
        }
        ll k = m - n;
        vector<ll> path;
        ll cur = 0;
        // 从大到小选节点，节点1一定会被选
        for (ll i = n; i >= 1; --i) {
            if (cur + (i - 1) <= k) {
                cur += (i - 1);
                path.push_back(i);
            }
        }
        // 标记主链上的节点
        vector<bool> inPath(n + 1, false);
        for (ll v : path) inPath[v] = true;
        // 其他节点
        vector<ll> others;
        for (ll v = 1; v <= n; ++v) {
            if (!inPath[v]) others.push_back(v);
        }
        // 输出根
        cout << path[0] << '\n';
        // 主链上的边
        for (size_t i = 1; i < path.size(); ++i) {
            cout << path[i-1] << ' ' << path[i] << '\n';
        }
        // 其余节点挂在1后面
        ll prev = 1;
        for (ll v : others) {
            cout << prev << ' ' << v << '\n';
            prev = v;
        }
    }
    return 0;
}

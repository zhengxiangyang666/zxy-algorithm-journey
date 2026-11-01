#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];

    // 如果最后一个位置已经匹配，可以向左传播得到 n 个匹配
    if (a.back() == b.back()) {
        cout << n << '\n';
        return;
    }

    vector<bool> seen(n + 1, false); // 记录右侧至少隔一个位置出现过的值
    int ans = -1; // 最右边可变成匹配的位置下标（0‑based）

    for (int i = n - 2; i >= 0; --i) {
        // 五个条件满足其一即可使位置 i 变成匹配
        if (a[i] == b[i] || a[i] == a[i + 1] || b[i] == b[i + 1] ||
            seen[a[i]] || seen[b[i]]) {
            ans = i;
            break;
        }
        // 当前 i 无法变成匹配，则把 i+1 位置的两个值加入 seen，
        // 供更左边的位置使用（相当于删除 i+1 后可以访问这些值）
        seen[a[i + 1]] = true;
        seen[b[i + 1]] = true;
    }

    // ans+1 即为最大匹配数（因为匹配可向左传播到位置 1）
    cout << ans + 1 << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}

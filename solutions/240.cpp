#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    string s;
    cin >> n >> s;

    // 计算整个字符串的差值 diff = (#a) - (#b)
    int diff = 0;
    for (char c : s) {
        if (c == 'a') diff++;
        else diff--;
    }

    // 如果已经平衡，不需要删除
    if (diff == 0) {
        cout << "0\n";
        return;
    }

    // 用 map 存储每个前缀和最后一次出现的位置（下标从 0 开始）
    // 初始前缀和为 0，位置为 -1（表示在第一个字符之前）
    map<int, int> last_occ;
    last_occ[0] = -1;

    int prefix = 0;   // 当前前缀和（a: +1, b: -1）
    int ans = n;      // 最短删除长度，初始为整个字符串长度

    for (int i = 0; i < n; ++i) {
        // 更新前缀和
        if (s[i] == 'a') prefix++;
        else prefix--;

        // 记录当前前缀和最后一次出现的位置（覆盖旧值）
        last_occ[prefix] = i;

        // 我们需要找一段连续子数组，其和为 diff
        // 即存在 j 使得 prefix[j] = prefix[i] - diff
        int need = prefix - diff;
        if (last_occ.count(need)) {
            // 子数组区间为 (last_occ[need]+1) 到 i，长度为 i - last_occ[need]
            ans = min(ans, i - last_occ[need]);
        }
    }

    // 如果最短长度等于 n，说明必须删除整个字符串
    if (ans == n) cout << "-1\n";
    else cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

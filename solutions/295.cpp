#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < m; ++i) cin >> b[i];

    // 前缀匹配：pref[i] = 在 a 中匹配 b[i] 的最左位置（0-indexed），若无法匹配则为 n
    vector<int> pref(m);
    int j = 0;
    for (int i = 0; i < m; ++i) {
        while (j < n && a[j] < b[i]) ++j;
        pref[i] = j;
        if (j < n) ++j; // 下次从下一个位置开始
    }

    // 后缀匹配：suf[i] = 在 a 中匹配 b[i] 的最右位置（0-indexed），若无法匹配则为 -1
    vector<int> suf(m);
    j = n - 1;
    for (int i = m - 1; i >= 0; --i) {
        while (j >= 0 && a[j] < b[i]) --j;
        suf[i] = j;
        if (j >= 0) --j;
    }

    // 检查是否已经可以
    if (pref.back() < n) {
        cout << "0\n";
        return;
    }

    const int INF = 1e9 + 5;
    int ans = INF;
    for (int i = 0; i < m; ++i) {
        int left = (i == 0) ? -1 : pref[i - 1];
        int right = (i == m - 1) ? n : suf[i + 1];
        if (right > left) {
            ans = min(ans, b[i]);
        }
    }
    cout << (ans == INF ? -1 : ans) << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

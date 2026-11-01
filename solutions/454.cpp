#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    
    vector<vector<char>> c(n + 2, vector<char>(m + 2));
    vector<vector<int>> ans(n + 2, vector<int>(m + 2, 2));
    vector<int> h(n + 2, 0), l(m + 2, 0);   // h 替代 len_l, l 替代 len_r
    
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> c[i][j];
            if (c[i][j] != '.') {
                ++h[i];
                ++l[j];
            } else {
                ans[i][j] = 1;   // '.' 用 1 表示
            }
        }
    }
    
    // 检查每行每列的非 '.' 个数是否均为偶数
    for (int i = 1; i <= n; ++i) {
        if (h[i] % 2) {
            cout << "-1\n";
            return;
        }
    }
    for (int j = 1; j <= m; ++j) {
        if (l[j] % 2) {
            cout << "-1\n";
            return;
        }
    }
    
    int point = 2;   // 2 -> B, 3 -> W (通过 point ^ 1 切换)
    // 处理竖直方向的 'U'
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (c[i][j] == 'U') {
                ans[i][j] = point;
                ans[i + 1][j] = point ^ 1;
                point ^= 1;
            }
        }
    }
    // 处理水平方向的 'L'
    for (int j = 1; j <= m; ++j) {
        for (int i = 1; i <= n; ++i) {
            if (c[i][j] == 'L') {
                ans[i][j] = point;
                ans[i][j + 1] = point ^ 1;
                point ^= 1;
            }
        }
    }
    
    // 输出结果
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (ans[i][j] == 1) cout << '.';
            else if (ans[i][j] == 2) cout << 'B';
            else if (ans[i][j] == 3) cout << 'W';
        }
        cout << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}

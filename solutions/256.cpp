#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int x, y;
        cin >> x >> y;
        int n = x + y;
        // 判断无解
        if ((x == 0 && n % 2 == 0) || n / 2 < x) {
            cout << "NO\n";
            continue;
        }
        cout << "YES\n";
        int mm = 2 * x + (n % 2);   // 链的长度（节点数）
        // 输出链上的边
        for (int i = 2; i <= mm; ++i) {
            cout << i - 1 << ' ' << i << '\n';
        }
        // 将剩余节点挂在 mm 上
        for (int i = mm + 1; i <= n; ++i) {
            cout << mm << ' ' << i << '\n';
        }
    }
    return 0;
}

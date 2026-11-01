#include <bits/stdc++.h>
using namespace std;

const int MOD = 676767677;

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        // n == 1 特判
        if (n == 1) {
            cout << (a[0] == 1 ? 2 : 0) << '\n';
            continue;
        }

        // 检查相邻差的绝对值是否 <= 1
        bool ok = true;
        for (int i = 1; i < n; ++i) {
            int diff = a[i] - a[i-1];
            if (diff < -1 || diff > 1) {
                ok = false;
                break;
            }
        }
        if (!ok) {
            cout << "0\n";
            continue;
        }

        int ans = 0;
        // 枚举第一个巫师的方向 (0:右, 1:左)
        for (int x1 = 0; x1 <= 1; ++x1) {
            int x_cur = x1;       // 当前的 x[i]
            int total = x1;       // 所有巫师中披风在左的总数
            bool valid = true;

            for (int i = 1; i < n; ++i) {
                int c = a[i] - a[i-1] + 1;   // c = a[i] - a[i-1] + 1
                int x_next = c - x_cur;
                if (x_next != 0 && x_next != 1) {
                    valid = false;
                    break;
                }
                total += x_next;
                x_cur = x_next;
            }

            if (!valid) continue;
            // 验证 a[0] 的条件: a[0] == x1 + (n - total)
            if (a[0] == x1 + n - total) {
                ++ans;
            }
        }

        cout << ans % MOD << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

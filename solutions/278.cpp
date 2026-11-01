#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        vector<int> cnt(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            cnt[a[i]]++;
        }
        // 找第一个没出现的数
        int x = -1;
        for (int i = 1; i <= n; ++i) {
            if (cnt[i] == 0) {
                x = i;
                break;
            }
        }
        if (x == -1) {  // 情况1：a是排列
            // 取前三个元素
            int p = a[0], q = a[1], r = a[2];
            for (int i = 0; i < k; ++i) {
                if (i % 3 == 0) cout << p << ' ';
                else if (i % 3 == 1) cout << q << ' ';
                else cout << r << ' ';
            }
            cout << '\n';
        } else {  // 情况2：有缺失的数
            int z = a[n-1];  // 最后一个元素
            int y = -1;
            for (int i = 1; i <= n; ++i) {
                if (i != x && i != z) {
                    y = i;
                    break;
                }
            }
            // 循环输出 x, y, z
            for (int i = 0; i < k; ++i) {
                if (i % 3 == 0) cout << x << ' ';
                else if (i % 3 == 1) cout << y << ' ';
                else cout << z << ' ';
            }
            cout << '\n';
        }
    }
    return 0;
}

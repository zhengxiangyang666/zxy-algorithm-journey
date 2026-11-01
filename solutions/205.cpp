#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;
    vector<string> strips(k);
    for (int i = 0; i < k; ++i) {
        cin >> strips[i];
    }

    // 每个位置的候选掩码
    vector<int> mask(n, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < k; ++j) {
            char c = strips[j][i];
            mask[i] |= (1 << (c - 'a'));
        }
    }

    // 获取 n 的所有约数（从小到大）
    vector<int> divisors;
    for (int d = 1; d <= n; ++d) {
        if (n % d == 0) divisors.push_back(d);
    }

    string ans;
    for (int d : divisors) {
        bool ok = true;
        vector<int> common_mask(d, (1 << 26) - 1); // 每个余数类初始全1
        for (int r = 0; r < d; ++r) {
            for (int i = r; i < n; i += d) {
                common_mask[r] &= mask[i];
                if (common_mask[r] == 0) {
                    ok = false;
                    break;
                }
            }
            if (!ok) break;
        }
        if (ok) {
            ans.resize(n);
            for (int r = 0; r < d; ++r) {
                int lowbit = common_mask[r] & -common_mask[r]; // 提取最低位1
                int bit = 0;
                while ((lowbit & 1) == 0) {
                    lowbit >>= 1;
                    bit++;
                }
                char ch = 'a' + bit;
                for (int i = r; i < n; i += d) {
                    ans[i] = ch;
                }
            }
            break; // 找到最小周期，退出
        }
    }

    cout << ans << '\n';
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

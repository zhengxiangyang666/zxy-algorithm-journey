#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    // 预计算 cost[i] = 购买 3^i 个西瓜的花费
    vector<ll> cost(60);
    cost[0] = 3;
    ll pow3 = 1; // 3^{i-1}
    for (int i = 1; i < 60; ++i) {
        cost[i] = 3 * cost[i-1] + pow3;
        pow3 *= 3;
    }

    int t;
    cin >> t;
    while (t--) {
        ll n, k;
        cin >> n >> k;

        // 转换为三进制（低位在前），用 long long 存储每位数量
        vector<ll> digits;
        ll tmp = n;
        ll min_k = 0;
        while (tmp > 0) {
            int d = tmp % 3;
            digits.push_back(d);
            min_k += d;
            tmp /= 3;
        }
        if (digits.empty()) digits.push_back(0);

        if (min_k > k) {
            cout << -1 << '\n';
            continue;
        }

        ll extra = k - min_k;
        ll remain = extra / 2; // 可进行的拆分次数

        // 从高位向低位拆分
        int m = digits.size();
        for (int i = m - 1; i >= 1; --i) {
            if (digits[i] == 0) continue;
            if (digits[i] <= remain) {
                // 全部拆分成低一级
                digits[i-1] += 3 * digits[i];
                remain -= digits[i];
                digits[i] = 0;
            } else {
                // 部分拆分
                digits[i-1] += 3 * remain;
                digits[i] -= remain;
                remain = 0;
                break;
            }
        }

        // 计算总花费
        ll ans = 0;
        for (size_t i = 0; i < digits.size(); ++i) {
            ans += digits[i] * cost[i];
        }
        cout << ans << '\n';
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;                     // 测试用例数量
    while (t--) {
        long long p, q;           // p: 单位直线段数量, q: L形数量
        cin >> p >> q;

        // 关键等式: (2n+1)(2m+1) = 2p + 4q + 1
        // 推导: 网格总边数 = 2nm + n + m = p + 2q
        // 两边乘2加1 => 4nm + 2n + 2m + 1 = 2p + 4q + 1
        // 左边因式分解 = (2n+1)(2m+1)
        long long T = 2 * p + 4 * q + 1;

        bool ok = false;
        long long n, m;

        // 枚举 T 的奇数因子 d (d >= 3)
        // 因为 2n+1 和 2m+1 都是 >=3 的奇数
        for (long long d = 3; d * d <= T; d += 2) {
            if (T % d == 0) {                 // d 是 T 的一个因子
                long long e = T / d;          // 对应的另一个因子
                if (e >= 3 && (e & 1)) {      // e 也必须 >=3 且为奇数
                    // 候选解1: 令 2n+1 = d, 2m+1 = e
                    n = (d - 1) / 2;
                    m = (e - 1) / 2;

                    // 必要条件: L形数量不能超过水平线段总数 和 竖直线段总数
                    // 水平线段数 = (n+1)*m , 竖直线段数 = n*(m+1)
                    if (q <= (n + 1) * m && q <= n * (m + 1)) {
                        ok = true;
                        break;
                    }

                    // 候选解2: 交换 n 和 m (即 2n+1 = e, 2m+1 = d)
                    swap(n, m);
                    if (q <= (n + 1) * m && q <= n * (m + 1)) {
                        ok = true;
                        break;
                    }
                }
            }
        }

        if (ok) {
            cout << n << " " << m << "\n";    // 输出任意一组可行解
        } else {
            cout << "-1\n";                   // 无解
        }
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 floor_div(i64 a, i64 b) {
    return a >= 0 ? a / b : (a - b + 1) / b;
}

i64 ceil_div(i64 a, i64 b) {
    return a >= 0 ? (a + b - 1) / b : a / b;
}

void solve() {
    i64 x, y;
    cin >> x >> y;

    i64 ans = LLONG_MAX;
    i64 best_k = 0, best_P = 0;

    for (i64 k = 0; ; ++k) {
        i64 S = k * (k + 1) / 2;
        if (S > x + y) break;

        i64 L = max(0LL, S - y);
        i64 R = min(x, S);
        if (L > R) continue;

        i64 num = x - y + S;
        i64 f = floor_div(num, 2);
        i64 c = ceil_div(num, 2);

        vector<i64> candidates = {L, R, f, c};

        for (i64 p : candidates) {
            if (p < L || p > R) continue;
            i64 dx = p - x;
            i64 dy = (S - p) - y;
            i64 dist = dx * dx + dy * dy;
            if (dist < ans) {
                ans = dist;
                best_k = k;
                best_P = p;
            }
        }
    }

    // 输出最小距离
    cout << ans << '\n';

    // 构造移动序列
    i64 k = best_k, P = best_P;
    vector<int> t(k + 1, 0);  // t[j] = 1 表示第 j 步增加 a，0 表示增加 b

    // 从大到小贪心选取权重，凑出 P
    for (i64 w = k; w >= 1; --w) {
        if (P >= w) {
            int j = k - w + 1;  // 权重 w 对应第 j 步
            t[j] = 1;
            P -= w;
        }
    }

    // 输出移动次数
    cout << k << '\n';

    // 输出每一步的选择：'A' 表示增加 a，'B' 表示增加 b
    for (int j = 1; j <= k; ++j) {
        cout << (t[j] ? 'A' : 'B');
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

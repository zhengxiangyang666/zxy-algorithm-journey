#include <bits/stdc++.h>
using namespace std;
using LL = long long;

// 计算 1 到 n 所有整数的数字和
LL calc(LL n) {
    if (n <= 0) return 0;
    if (n < 10) return n * (n + 1) / 2;
    
    LL base = 1;
    int len = 0;               // len = 位数 - 1
    while (base * 10 <= n) {
        base *= 10;
        ++len;
    }
    
    LL first = n / base;       // 最高位数字
    LL r = n % base;           // 剩余部分
    
    // 单组完整低位贡献：len * 45 * 10^{len-1}
    LL lowPartSum = (LL)len * 45 * (base / 10);
    
    // p1: 最高位为 1 ~ first-1 的完整组贡献 + 所有 first 组的完整低位贡献
    LL p1 = first * (first - 1) / 2 * base + first * lowPartSum;
    // p2: 最高位为 first 的数字中，最高位贡献 + 剩余低位贡献
    LL p2 = first * (r + 1) + calc(r);
    
    return p1 + p2;
}

void solve() {
    LL k;
    cin >> k;
    
    int d = 1;
    LL base = 1;
    // 定位第 k 位所在的数字是几位数（d）
    while (k > 9 * base * d) {
        k -= 9 * base * d;
        ++d;
        base *= 10;
    }
    
    LL st = base;                     // 当前区间第一个数字（如 d=3 时 st=100）
    LL index = (k - 1) / d;           // 偏移的数字个数（0‑based）
    LL r = (k - 1) % d + 1;           // 需要取目标数字的前 r 位
    LL num = st + index;              // 包含第 k 位的完整数字
    
    // 三部分数字和
    LL p1 = calc(st - 1);                               // 所有位数 < d 的数字的数字和
    LL p2 = calc(st + index - 1) - calc(st - 1);        // 同位数且小于 num 的数字的数字和
    string s = to_string(num);
    LL p3 = 0;
    for (int i = 0; i < r; ++i) {
        p3 += s[i] - '0';
    }
    
    cout << p1 + p2 + p3 << '\n';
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

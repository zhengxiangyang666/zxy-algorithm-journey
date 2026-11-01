#include <iostream>
using namespace std;

// 全局变量，对应Java的静态成员变量
long long d, x, y, px, py;

// 扩展欧几里得算法，保持与Java完全相同的递归逻辑
void exgcd(long long a, long long b) {
    if (b == 0) {
        d = a;
        x = 1;
        y = 0;
    } else {
        exgcd(b, a % b);
        px = x;
        py = y;
        x = py;
        y = px - py * (a / b);
    }
}

// 快速幂，计算 num^pow % mod
long long power(long long num, long long pow, long long mod) {
    long long ans = 1;
    while (pow > 0) {
        if (pow & 1) {
            ans = (ans * num) % mod;
        }
        num = (num * num) % mod;
        pow >>= 1;
    }
    return ans;
}

// 费马小定理求逆元，要求mod为质数且num与mod互质
long long fermat(long long num, long long mod) {
    return power(num, mod - 2, mod);
}

int main() {
    // 扩展欧几里得算法例子
    int a = 220;
    int b = 170;
    exgcd(a, b);
    cout << "gcd(" << a << ", " << b << ")" << " = " << d << endl;
    cout << "x = " << x << ", " << " y = " << y << endl;

    // 扩展欧几里得算法可以去求逆元
    cout << "求逆元测试开始" << endl;
    long long mod = 1000000007;
    long long test = 10000000;
    for (long long num = 1; num <= test; num++) {
        exgcd(num, mod);
        x = (x % mod + mod) % mod;
        if (x != fermat(num, mod)) {
            cout << "出错了!" << endl;
        }
    }
    cout << "求逆元测试结束" << endl;

    return 0;
}

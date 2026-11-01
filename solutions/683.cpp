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

// 龟速乘，防止溢出，对应Java的multiply方法
long long multiply(long long a, long long b, long long mod) {
    a = (a % mod + mod) % mod;
    b = (b % mod + mod) % mod;
    long long ans = 0;
    while (b != 0) {
        if (b & 1) {
            ans = (ans + a) % mod;
        }
        a = (a + a) % mod;
        b >>= 1;
    }
    return ans;
}

// 快速幂，使用龟速乘实现，对应Java的power方法
long long power(long long a, long long b, long long mod) {
    long long ans = 1;
    while (b > 0) {
        if (b & 1) {
            ans = multiply(ans, a, mod);
        }
        a = multiply(a, a, mod);
        b >>= 1;
    }
    return ans;
}

// 计算最终结果，对应Java的compute方法
long long compute(long long n, long long m, long long l) {
    long long mod = n + 1;
    exgcd(power(2, m, mod), mod);
    long long x0 = (x % mod + mod) % mod;
    return multiply(x0, l, mod);
}

int main() {
    long long n, m, l;
    cin >> n >> m >> l;
    cout << compute(n, m, l) << endl;
    return 0;
}

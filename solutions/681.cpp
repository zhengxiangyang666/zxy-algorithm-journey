#include <iostream>
using namespace std;

// 全局变量，对应Java中的静态成员变量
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

int main() {
    long long a, b;
    cin >> a >> b;
    exgcd(a, b);
    // 输出最小正整数解：(x % b + b) % b
    cout << (x % b + b) % b << endl;
    return 0;
}

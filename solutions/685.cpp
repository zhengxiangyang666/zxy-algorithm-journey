#include <cstdio>
#include <cmath>
using namespace std;

// 全局变量，对应 Java 的静态成员
long long d, x, y, px, py;

// 扩展欧几里得算法，与 Java 版本完全一致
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
    long long x1, x2, m, n, l;
    scanf("%lld %lld %lld %lld %lld", &x1, &x2, &m, &n, &l);

    long long a, c;
    if (x1 < x2) {
        a = m - n;
        c = x2 - x1;
    } else {
        a = n - m;
        c = x1 - x2;
    }
    if (a < 0) {
        a = -a;
        c = l - c;
    }

    exgcd(a, l);
    if (c % d != 0) {
        printf("Impossible\n");
    } else {
        long long x0 = x * (c / d);
        long long xd = l / d;
        // 将 x0 调整为最小正整数解
        if (x0 < 0) {
            x0 += (1 - x0 + xd - 1) / xd * xd;
        } else {
            x0 -= (x0 - 1) / xd * xd;
        }
        printf("%lld\n", x0);
    }
    return 0;
}

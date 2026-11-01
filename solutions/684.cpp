#include <cstdio>
#include <cstdlib>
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
    int T;
    scanf("%d", &T);
    while (T--) {
        long long a, b, c;
        scanf("%lld %lld %lld", &a, &b, &c);
        exgcd(a, b);
        if (c % d != 0) {
            printf("-1\n");
            continue;
        }
        // 得到特解
        x *= c / d;
        y *= c / d;
        long long xd = b / d;
        long long yd = a / d;
        // 调整 x 为最小正整数
        long long times;
        if (x < 0) {
            times = (1 - x + xd - 1) / xd;   // 向上取整
            x += xd * times;
            y -= yd * times;
        } else {
            times = (x - 1) / xd;             // 向下取整
            x -= xd * times;
            y += yd * times;
        }
        // 此时 (x, y) 是 x 为最小正整数的一组解
        if (y <= 0) {
            // 无正整数解：输出 x 的最小正数，以及 y 能取得的最小正数
            long long min_y = y + yd * ((1 - y + yd - 1) / yd);
            printf("%lld %lld\n", x, min_y);
        } else {
            // 有正整数解：计算解的个数以及极值
            long long cnt = (y - 1) / yd + 1;          // 正整数解的个数
            long long x_min = x;                       // x 的最小正值
            long long y_min = y - (y - 1) / yd * yd;   // y 的最小正值
            long long x_max = x + (y - 1) / yd * xd;   // x 的最大正值
            long long y_max = y;                       // y 的最大正值
            printf("%lld %lld %lld %lld %lld\n", cnt, x_min, y_min, x_max, y_max);
        }
    }
    return 0;
}

#include <cstdio>
#include <cstdlib>
using namespace std;

// 递归 gcd，与 Java 版本完全一致
long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {
    int cases;
    scanf("%d", &cases);
    for (int t = 1; t <= cases; ++t) {
        long long x1, y1, x2, y2;
        scanf("%lld %lld %lld %lld", &x1, &y1, &x2, &y2);
        long long dx = x1 - x2;
        if (dx < 0) dx = -dx;
        long long dy = y1 - y2;
        if (dy < 0) dy = -dy;
        long long ans = gcd(dx, dy) + 1;
        printf("Case %d: %lld\n", t, ans);
    }
    return 0;
}

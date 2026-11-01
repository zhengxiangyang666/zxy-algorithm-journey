#include <cstdio>
#include <cstdlib>   // for llabs
using namespace std;

// 递归 gcd，与 Java 版本完全一致
long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {
    int cases;
    scanf("%d", &cases);
    for (int t = 1; t <= cases; ++t) {
        int n;
        scanf("%d", &n);
        long long edges = 0;
        double area = 0.0;
        long long x = 0, y = 0;
        for (int i = 0; i < n; ++i) {
            long long dx, dy;
            scanf("%lld %lld", &dx, &dy);
            // 边上的格点数：累加 gcd(|dx|,|dy|)
            edges += gcd(llabs(dx), llabs(dy));
            // 鞋带公式（叉积累加），化简后为 x*dy - dx*y
            area += (double)(x * dy - dx * y);
            x += dx;
            y += dy;
        }
        area = area / 2.0;          // 多边形有向面积
        if (area < 0) area = -area; // 取绝对值（题目保证逆时针，但安全处理）
        // Pick 定理：内部格点数 = 面积 - 边界格点数/2 + 1
        long long inners = (long long)area - edges / 2 + 1;
        printf("Scenario #%d:\n", t);
        printf("%lld %lld %.1f\n\n", inners, edges, area);
    }
    return 0;
}

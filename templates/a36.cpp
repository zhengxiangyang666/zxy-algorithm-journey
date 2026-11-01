#include <bits/stdc++.h>
using namespace std;
using ld = long double;

// 用 pair 表示点
using Pt = pair<ld, ld>;

// 计算多边形面积（传入点集，必须按顺序）
ld polygonArea(const vector<Pt>& poly) {
    ld area = 0;
    int n = poly.size();
    
    for (int i = 0; i < n; ++i) {
        // 取出当前点和下一个点（最后一个点的下一个点是第一个点）
        ld x1 = poly[i].first, y1 = poly[i].second;
        ld x2 = poly[(i + 1) % n].first, y2 = poly[(i + 1) % n].second;
        
        // 累加叉积: x1 * y2 - y1 * x2
        area += (x1 * y2 - y1 * x2);
    }
    
    // 取绝对值并除以 2
    return fabsl(area) / 2.0L;
}

int main() {
    vector<Pt> poly = {{0, 0}, {3, 0}, {0, 4}};
    cout << polygonArea(poly) << "\n"; // 输出 6
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using ld = long double;
const ld EPS = 1e-12L;
防止共线

bool segmentIntersect(ld ax, ld ay, ld bx, ld by,
                      ld cx, ld cy, ld dx, ld dy) {
    // 1. 快速排斥（绝不可少，防止共线不重叠误判）
    if (max(ax, bx) < min(cx, dx) - EPS || max(cx, dx) < min(ax, bx) - EPS ||
        max(ay, by) < min(cy, dy) - EPS || max(cy, dy) < min(ay, by) - EPS)
        return false;

    // 2. 直接内联计算叉积并乘起来判断符号
    ld c1 = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
    ld c2 = (bx - ax) * (dy - ay) - (by - ay) * (dx - ax);
    ld c3 = (dx - cx) * (ay - cy) - (dy - cy) * (ax - cx);
    ld c4 = (dx - cx) * (by - cy) - (dy - cy) * (bx - cx);

    // 3. 判断是否跨立
    return (c1 * c2 <= 0) && (c3 * c4 <= 0);
}

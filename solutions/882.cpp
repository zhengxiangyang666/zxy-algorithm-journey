#include <bits/stdc++.h>
using namespace std;

using d64 = long double; // 统一使用 d64 作为浮点类型别名
const d64 EPS = 1e-12L;

// 符号判断
int sgn(d64 x) {
    if (x > EPS) return 1;
    if (x < -EPS) return -1;
    return 0;
}

// 叉积 (B-A) x (C-A)
d64 cross(d64 ax, d64 ay, d64 bx, d64 by, d64 cx, d64 cy) {
    return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
}

// 点积 (B-A) . (C-A)
d64 dot(d64 ax, d64 ay, d64 bx, d64 by, d64 cx, d64 cy) {
    return (bx - ax) * (cx - ax) + (by - ay) * (cy - ay);
}

// 两点距离平方
d64 dist2(d64 x1, d64 y1, d64 x2, d64 y2) {
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

// 圆心 C 到线段 AB 的最短距离平方
d64 pointToSegmentDist2(d64 ax, d64 ay, d64 bx, d64 by, d64 cx, d64 cy) {
    // 投影在 A 左侧
    if (sgn(dot(ax, ay, bx, by, cx, cy)) <= 0) 
        return dist2(ax, ay, cx, cy);
    // 投影在 B 右侧
    if (sgn(dot(bx, by, ax, ay, cx, cy)) <= 0) 
        return dist2(bx, by, cx, cy);
    // 投影在线段内部：面积平方 / 底边平方
    d64 area2 = fabsl(cross(ax, ay, bx, by, cx, cy));
    return (area2 * area2) / dist2(ax, ay, bx, by);
}

void solve() {
    int n, q;
    cin >> n >> q;
    
    // 存储凸多边形顶点
    vector<d64> px(n), py(n);
    for (int i = 0; i < n; ++i) {
        cin >> px[i] >> py[i];
    }
    
    cout << fixed << setprecision(10);
    
    for (int i = 0; i < q; ++i) {
        d64 x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        
        // 1. 计算圆心 C 和半径平方 R2
        d64 cx = (x1 + x2) / 2.0L;
        d64 cy = (y1 + y2) / 2.0L;
        d64 R2 = dist2(x1, y1, x2, y2) / 4.0L;
        
        bool inside = true;
        d64 min_d2 = 1e30L; // 初始化一个极大的值
        
        // 2. 遍历多边形的每一条边
        for (int j = 0; j < n; ++j) {
            d64 ax = px[j], ay = py[j];
            d64 bx = px[(j + 1) % n], by = py[(j + 1) % n];
            
            // 判断圆心是否在内部（逆时针多边形，点在左侧叉积 >= 0）
            if (sgn(cross(ax, ay, bx, by, cx, cy)) < 0) {
                inside = false;
            }
            
            // 计算圆心到当前线段的最短距离平方
            d64 d2 = pointToSegmentDist2(ax, ay, bx, by, cx, cy);
            min_d2 = min(min_d2, d2);
        }
        
        // 3. 如果在内部，最小距离平方就是 0（直接选圆心）
        if (inside) {
            min_d2 = 0;
        }
        
        // 4. 输出答案：最小距离平方 + 随机落点的固有代价 R^2/2
        d64 ans = min_d2 + R2 / 2.0L;
        cout << ans << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}

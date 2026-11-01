#include <iostream>
#include <algorithm>
#include <cstdio>

using namespace std;

const int MAXN = 1001;
const double sml = 1e-6;

double a[MAXN], b[MAXN];
double diff[MAXN]; // 存储 a[i] - x * b[i]
int n, k;

// 自定义降序比较函数
bool cmp(double x, double y) {
    return x > y;
}

// 检查是否存在选取 k 个数据使得 sum(a) / sum(b) >= x
bool check(double x) {
    for (int i = 1; i <= n; i++) {
        diff[i] = a[i] - x * b[i];
    }
    // 按结余从大到小排序
    sort(diff + 1, diff + n + 1, cmp);
    double sum = 0;
    for (int i = 1; i <= k; i++) {
        sum += diff[i];
    }
    return sum >= 0;
}

int main() {
    while (cin >> n >> k) {
        if (n == 0 && k == 0) break;
        k = n - k; // 需要选取的数量
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= n; i++) cin >> b[i];

        double l = 0, r = 0;
        for (int i = 1; i <= n; i++) r += a[i]; // 上界取所有 a 的和
        double ans = 0;
        while (l < r && r - l >= sml) {
            double mid = (l + r) / 2;
            if (check(mid)) {
                ans = mid;
                l = mid + sml;
            } else {
                r = mid - sml;
            }
        }
        // 四舍五入到整数并乘以 100
        int result = (int)(100 * (ans + 0.005));
        cout << result << endl;
    }
    return 0;
}

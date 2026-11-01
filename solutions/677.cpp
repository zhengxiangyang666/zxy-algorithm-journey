#include <iostream>
#include <algorithm>
#include <cstring>
#include <cmath>
using namespace std;

const int MAXN = 255;
const int MAXW = 1005;
const double NA = -1e9;
const double sml = 1e-6;

int weight[MAXN], talent[MAXN];
double value[MAXN];
int n, w;

// 一维 DP (空间压缩)
bool check1(double x) {
    for (int i = 1; i <= n; ++i)
        value[i] = talent[i] - x * weight[i];

    double dp[MAXW];
    dp[0] = 0;
    for (int j = 1; j <= w; ++j) dp[j] = NA;

    for (int i = 1; i <= n; ++i) {
        for (int p = w; p >= 0; --p) {
            if (dp[p] == NA) continue;
            int j = p + weight[i];
            if (j >= w)
                dp[w] = max(dp[w], dp[p] + value[i]);
            else
                dp[j] = max(dp[j], dp[p] + value[i]);
        }
    }
    return dp[w] >= 0;
}

// 二维 DP (便于理解)
bool check2(double x) {
    for (int i = 1; i <= n; ++i)
        value[i] = talent[i] - x * weight[i];

    double dp[MAXN][MAXW];
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= w; ++j)
            dp[i][j] = NA;

    dp[0][0] = 0;
    for (int i = 1; i <= n; ++i) {
        // 不选第 i 头牛
        for (int j = 0; j <= w; ++j)
            dp[i][j] = dp[i-1][j];

        // 选第 i 头牛
        for (int j = 0; j <= w; ++j) {
            if (dp[i-1][j] == NA) continue;
            int nj = j + weight[i];
            if (nj >= w)
                dp[i][w] = max(dp[i][w], dp[i-1][j] + value[i]);
            else
                dp[i][nj] = max(dp[i][nj], dp[i-1][j] + value[i]);
        }
    }
    return dp[n][w] >= 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> w;
    for (int i = 1; i <= n; ++i)
        cin >> weight[i] >> talent[i];

    double l = 0, r = 0;
    for (int i = 1; i <= n; ++i) r += talent[i];  // 宽松上界
    double ans = 0;

    while (l < r && r - l >= sml) {
        double mid = (l + r) / 2;
        if (check1(mid)) {   // 可换成 check2
            ans = mid;
            l = mid + sml;
        } else {
            r = mid - sml;
        }
    }

    // 加微小值避免向下取整误差
    ans += 1e-9;
    cout << int(ans * 1000) << endl;
    return 0;
}

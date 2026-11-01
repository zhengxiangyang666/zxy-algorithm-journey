#include <cstdio>      // 用于 scanf / printf
#include <algorithm>   // 用于 max 函数
using namespace std;

typedef long long ll;          // 定义 long long 的别名 ll
const int maxn = 200010;       // 数组的最大大小，足够覆盖所有可能用到的下标

int n, m;                      // n: 序列个数, m: 求和的上界
int a[maxn];                   // 临时存储当前序列的每个数
bool vis[maxn];                // 标记数组，用于计算 MEX

void solve() {
    // 读入 n 和 m，注意原题中 n,m 可能是 int，但求和可能要用 ll
    scanf("%d%d", &n, &m);
    ll M = 0;                  // 所有序列的第二个 MEX 的最大值（即分析中的 M）

    // 处理每个序列
    for (int i = 0; i < n; ++i) {
        int t;                 // 当前序列的长度
        scanf("%d", &t);
        // 清空 vis 数组中当前序列会用到的部分（0 到 t+5）
        // 因为 MEX 最大不会超过 t+1，多清几个防止越界
        for (int j = 0; j <= t + 1; ++j) {
            vis[j] = false;
        }
        // 读入当前序列的 t 个数
        for (int j = 1; j <= t; ++j) {
            scanf("%d", &a[j]);
            // 只关心数值 <= t+4 的数字，因为更大的数字不影响前两个 MEX
            if (a[j] <= t ) {
                vis[a[j]] = true;   // 标记该数字出现过
            }
        }

        // 找第一个 MEX（记作 m1）
        int mex = 0;
        while (vis[mex]) {          // 从 0 开始找到第一个未标记的位置
            ++mex;
        }

        // 把 m1 加入集合（标记为已出现），以便找第二个 MEX
        vis[mex] = true;

        // 找第二个 MEX（记作 m2）
        while (vis[mex]) {          // 继续往后找第一个未标记的位置
            ++mex;
        }
        // 此时 mex 就是第二个 MEX

        // 更新全局最大值 M
        if (mex > M) M = mex;
    }

    // 根据 M 和 m 的关系，用公式直接输出总和
    if (M >= m) {
        // 情况1: M >= m，所有 f(i) = M，共 m+1 项
        printf("%lld\n", (m + 1LL) * M);
    }
    else {
        // 情况2: M < m
        // 前 M 项（i=0..M-1）贡献 M*M
        // 后 (m-M+1) 项（i=M..m）贡献等差数列和 (M+m)*(m-M+1)/2
        ll ans = M * M + (M + m) * (m - M + 1LL) / 2;
        printf("%lld\n", ans);
    }
}

int main() {
    int t;                       // 测试用例个数
    scanf("%d", &t);
    while (t--) {                // 循环处理每个测试用例
        solve();
    }
    return 0;
}

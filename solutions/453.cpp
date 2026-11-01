#include <iostream>
#include <vector>
using namespace std;

const int MAXN = 3005;
int a[MAXN][MAXN];
int cnt[MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        for (int i = 1; i <= n; ++i) {
            string s;
            cin >> s;
            for (int j = 1; j <= n; ++j) {
                a[i][j] = s[j-1] - '0';
                cnt[i][j] = 0;
            }
        }

        int ans = 0;
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                // 应用从上面传下来的翻转次数
                cnt[i][j] %= 2;
                if (cnt[i][j]) a[i][j] = 1 - a[i][j];   // 用取模形式翻转

                // 如果还是 1，必须在当前格子操作
                if (a[i][j]) {
                    a[i][j] = 0;          // 翻转自身为 0
                    ans++;
                    cnt[i][j]++;          // 记录这次操作
                }

                cnt[i][j] %= 2;

                // 只有这一格最终被翻转了，才向下传播三角形
                if (cnt[i][j]) {
                    a[i+1][j] = 1 - a[i+1][j];    // 正下方
                    cnt[i+1][j-1]++;              // 左下分支
                    cnt[i+1][j+1]++;              // 右下分支
                    // 修正：左右分支在 (i+2, j) 重叠，需补一次（边界没有重叠）
                    if (j != 1 && j != n) {
                        cnt[i+2][j]++;
                    }
                }
            }
        }
        cout << ans << '\n';
    }
    return 0;
}

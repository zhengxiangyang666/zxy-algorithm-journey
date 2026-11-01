#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int n, k, a[N], b[N];

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        b[i] = a[i];          // 备份原数组，用于排序求第 k-1 小
    }

    // 特判：当 k < 3 时，一定可以变成回文
    // 因为可以不断删除第1小或第2小的元素，最终剩下空串或单个字符（回文）
    if (k < 3) {
        cout << "YES\n";
        return;
    }

    // 排序得到第 k-1 小的值（第 k-1 小对应下标 k-1）
    sort(b + 1, b + n + 1);
    int num = b[k - 1];       // 第 k-1 小的数值
    int c = 0;
    // 收集原序列中所有 ≤ num 的元素，保持原顺序放入 b[1..c]
    for (int i = 1; i <= n; ++i) {
        if (a[i] <= num) {
            b[++c] = a[i];
        }
    }

    // 情况二：收集的元素个数 c >= k
    // 这意味着 num 出现了至少 k 次，即第 k-1 小 == 第 k 小
    // 此时可以删除一部分值为 num 的元素来尝试构造回文
    if (c >= k) {
        int l = 1, r = c;     // 双指针
        int len = 0;          // 记录在删除部分 num 后能获得的最大回文长度
        while (l <= r) {
            if (b[l] != b[r]) {
                // 两端不相等，只能尝试删除其中等于 num 的那一侧
                if (b[l] == num) {
                    l++;      // 删除左边的 num
                }
                else if (b[r] == num) {
                    r--;      // 删除右边的 num
                }
                else {
                    // 两端都不等于 num，且不相等，无法通过删除 num 使它们相等
                    cout << "NO\n";
                    return;
                }
            }
            else {
                // 两端相等，可以保留这一对
                len++;
                l++;
                r--;
                // 如果中间只剩一个元素或已交叉，则中心可以额外保留一个元素
                if (l - r < 2) {
                    len++;
                }
            }
        }
        // 能够保留的最大元素个数必须至少为 k-1（前 k-1 个最小值必须存在）
        if (len >= k - 1) cout << "YES\n";
        else cout << "NO\n";
        return;
    }

    // 情况一：c < k，即收集的元素个数恰好为 k-1
    // 此时必须保留的元素固定，直接判断它们本身是否回文
    bool flag = true;
    for (int i = 1; i <= c / 2; ++i) {
        if (b[i] != b[c - i + 1]) {
            flag = false;
            break;
        }
    }
    if (flag) cout << "YES\n";
    else cout << "NO\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

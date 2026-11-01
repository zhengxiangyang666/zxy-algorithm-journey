#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<ll> b(2 * n);
        for (int i = 0; i < 2 * n; ++i) {
            cin >> b[i];
        }
        sort(b.begin(), b.end());
        
        vector<ll> a(2 * n + 1);
        // 奇数下标（0-based: 0,2,4,...,2n）放最大的 n+1 个数
        for (int i = 0; i <= n; ++i) {
            a[2 * i] = b[n - 1 + i];
        }
        // 偶数下标（1,3,...,2n-3）放最小的 n-1 个数
        for (int i = 0; i < n - 1; ++i) {
            a[2 * i + 1] = b[i];
        }
        // 计算缺失的 a[2n-1]（0-based 索引 2n-1）
        ll sum_large = 0, sum_small = 0;
        for (int i = n - 1; i < 2 * n; ++i) sum_large += b[i];
        for (int i = 0; i < n - 1; ++i) sum_small += b[i];
        a[2 * n - 1] = sum_large - sum_small;
        
        for (int i = 0; i < 2 * n + 1; ++i) {
            cout << a[i] << " \n"[i == 2 * n];
        }
    }
    return 0;
}

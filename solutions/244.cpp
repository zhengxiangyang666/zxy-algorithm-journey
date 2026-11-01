#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        // 需要模拟的次数：最多 3 次
        int steps = min(k, 2 + (k % 2));

        for (int step = 0; step < steps; ++step) {
            vector<int> freq(n + 2, 0); // 数字范围 0~n，多开一点安全
            for (int v : a) {
                if (v <= n) freq[v]++;  // 大于 n 的数实际上不可能出现，但安全处理
            }
            // 计算 MEX
            int mex = 0;
            while (freq[mex]) ++mex;

            // 构造新数组
            vector<int> new_a(n);
            for (int i = 0; i < n; ++i) {
                if (a[i] < mex && freq[a[i]] == 1) {
                    new_a[i] = a[i];   // 保持不变
                } else {
                    new_a[i] = mex;    // 变成 mex
                }
            }
            a = move(new_a);
        }

        long long sum = 0;
        for (int v : a) sum += v;
        cout << sum << '\n';
    }
    return 0;
}

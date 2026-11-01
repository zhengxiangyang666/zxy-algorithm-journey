#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    vector<int> freq(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        freq[a[i]]++;
    }

    // 找到第一个缺失的数字 M
    int M = 0;
    while (M <= n && freq[M] > 0) ++M;
    // M 一定 <= n

    // 差分数组，下标 0..n+1
    vector<int> diff(n + 2, 0);
    for (int m = 0; m <= M; ++m) {
        int l = freq[m];      // 对于 m=M，freq[M]=0
        int r = n - m;
        if (l <= r) {
            diff[l]++;
            diff[r + 1]--;
        }
    }

    // 前缀和得到每个 k 的答案
    int cur = 0;
    for (int k = 0; k <= n; ++k) {
        cur += diff[k];
        cout << cur << (k == n ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

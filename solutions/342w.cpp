#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m, q;
        cin >> n >> m >> q;

        vector<ll> a(n), b(m);
        for (int i = 0; i < n; ++i) cin >> a[i];
        for (int i = 0; i < m; ++i) cin >> b[i];

        // 降序排序
        sort(a.rbegin(), a.rend());
        sort(b.rbegin(), b.rend());

        // 前缀和
        vector<ll> preA(n + 1, 0), preB(m + 1, 0);
        for (int i = 0; i < n; ++i) preA[i + 1] = preA[i] + a[i];
        for (int i = 0; i < m; ++i) preB[i + 1] = preB[i] + b[i];

        // 合并两个降序数组，并记录来源
        vector<pair<ll, int>> merged; // (value, fromA)  fromA=1表示来自a，0来自b
        for (ll v : a) merged.emplace_back(v, 1);
        for (ll v : b) merged.emplace_back(v, 0);
        sort(merged.rbegin(), merged.rend()); // 按值降序

        // 合并后的前缀和 及 前i个中来自a的个数
        vector<ll> preM(n + m + 1, 0);
        vector<int> cntA(n + m + 1, 0);
        for (int i = 0; i < n + m; ++i) {
            preM[i + 1] = preM[i] + merged[i].first;
            cntA[i + 1] = cntA[i] + merged[i].second;
        }

        while (q--) {
            int x, y, z;
            cin >> x >> y >> z;

            // 情况1：全局前z个中来自a的超过x
            if (cntA[z] > x) {
                cout << preA[x] + preB[z - x] << '\n';
            }
            // 情况2：全局前z个中来自b的超过y
            else if ((z - cntA[z]) > y) {
                cout << preA[z - y] + preB[y] << '\n';
            }
            // 情况3：都不超过，直接取全局前z个
            else {
                cout << preM[z] << '\n';
            }
        }
    }
    return 0;
}

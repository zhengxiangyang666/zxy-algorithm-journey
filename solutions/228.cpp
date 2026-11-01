#include<iostream>
#include<vector>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, k, q;
        cin >> n >> k >> q;
        vector<bool> min_cover(n, false), mex_cover(n, false);
        vector<tuple<int, int, int>> constraints(q);
        for (int i = 0; i < q; ++i) {
            int c, l, r;
            cin >> c >> l >> r;
            --l; --r;
            if (c == 1) {
                for (int j = l; j <= r; ++j) min_cover[j] = true;
            }
            else {
                for (int j = l; j <= r; ++j) mex_cover[j] = true;
            }
        }
        vector<int> a(n, 0);
        vector<int> mex_only_pos;
        for (int i = 0; i < n; ++i) {
            if (min_cover[i] && mex_cover[i]) {
                a[i] = k + 1;               // 同时被覆盖，放大于k的数
            }
            else if (min_cover[i]) {
                a[i] = k;                   // 只被min覆盖，放k
            }
            else if (mex_cover[i]) {
                mex_only_pos.push_back(i);   // 只被MEX覆盖，暂存
            }
            else {
                a[i] = 1e9;                 // 无约束，放一个大数
            }
        }
        // 给只被MEX覆盖的位置赋值 0,1,...,k-1,0,1,...
        for (size_t idx = 0; idx < mex_only_pos.size(); ++idx) {
            a[mex_only_pos[idx]] = idx % k;
        }
        // 输出
        for (int i = 0; i < n; ++i) {
            cout << a[i] << " \n"[i == n - 1];
        }
    }
    return 0;
}

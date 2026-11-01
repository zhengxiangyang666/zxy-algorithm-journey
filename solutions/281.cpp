#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios::sync_with_stdio(false), cin.tie(0);
    int nTests; cin >> nTests;
    while (nTests--) {
        int nVals; cin >> nVals;
        vector<int> vals(nVals);
        for (int& val : vals) cin >> val;

        int total = nVals * (nVals + 1) * (nVals + 2) / 6;  // 所有子数组长度和
        for (int i = 0; i + 1 < nVals; ++i) {
            if (vals[i] < vals[i + 1]) {
                total -= (i + 1) * (nVals - i - 1);  // 减去这个上升对贡献的次数
            }
        }
        cout << total << '\n';
    }
    return 0;
}

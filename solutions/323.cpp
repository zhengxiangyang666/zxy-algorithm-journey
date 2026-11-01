#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> a(n, vector<int>(n));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                cin >> a[i][j];
        vector<int> suff(n);
        for (int i = 0; i < n; ++i) {
            int cnt = 0;
            for (int j = n-1; j >= 0 && a[i][j] == 1; --j) ++cnt;
            suff[i] = cnt;
        }
        sort(suff.begin(), suff.end());
        int ans = 1;
        for (int v : suff) if (v >= ans) ++ans;
        cout << min(ans, n) << '\n';
    }
    return 0;
}

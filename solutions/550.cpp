#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n;
    cin >> n;
    vector<vector<int>> k(n);
    vector<int> vals;
    for (int i = 0; i < n; ++i) {
        int m;
        cin >> m;
        k[i].resize(m);
        for (int j = 0; j < m; ++j) {
            cin >> k[i][j];
            vals.push_back(k[i][j]);
        }
    }
    sort(vals.begin(), vals.end());
    i64 s = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 1; j < (int)k[i].size(); ++j) {
            int a = k[i][j - 1];
            int b = k[i][j];
            if (a > b) {
                ++s;
            }
            else {
                int pos = lower_bound(vals.begin(), vals.end(), a) - vals.begin();
                if (pos + 1 < vals.size() && vals[pos + 1] == b) {
                }
                else {
                    ++s;
                }
            }
        }
    }
    i64 c = n + s - 1;
    cout << s << " " << c << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> ans;
    if (k < n || k >= 2 * n) {
        cout << "No" << endl;
        return;
    }
    cout << "Yes" << endl;
    ans.push_back(1);
    int m = k - n + 1;
    for (int i = 2; i <= m; ++i) {
        ans.push_back(i);
        ans.push_back(i - 1);
    }
    ans.push_back(m);
    for (int i = m + 1; i <= n; ++i) {
        ans.push_back(i);
        ans.push_back(i);
    }
    for (int v : ans) cout << v << ' ';
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int mp[9] = {0,1,2,3,5,6,7,8,9};
void solve() {
    i64 k;
    cin >> k;
    vector<int> ans;
    while (k > 0) {
        ans.push_back(mp[k % 9]);
        k /= 9;
    }
    for (int i = (int)ans.size() - 1; i >= 0; --i) {
        cout << ans[i];
    }
    cout << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

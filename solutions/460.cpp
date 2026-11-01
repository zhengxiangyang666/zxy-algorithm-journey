#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n;
    cin >> n;
    vector<i64> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    vector<i64> b = a;
    sort(b.begin(), b.end());
    vector<i64> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + b[i];
    for (int i = 0; i < n; ++i) {
        int pos = lower_bound(b.begin(), b.end(), a[i]) - b.begin(); 
        i64 leftCnt = pos;
        i64 leftSum = pref[pos];
        i64 rightCnt = n - pos - 1;
        i64 rightSum = pref[n] - pref[pos + 1];

        i64 distSum = (a[i] * leftCnt - leftSum) + (rightSum - a[i] * rightCnt);
        i64 ans = distSum + n;
        cout << ans<<" ";
    }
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

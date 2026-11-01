#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n, c;
    cin >> n >> c;
    vector<int>a(n)
    for (int i = 0; i < n; i++)cin >> a[i];
    int mid = n  / 2+1;
    i64 ans = 0;
    for (int i = mid; mid < n; i++) ans += a[i]-c;
    for (int i = 0; i < mid; i++) ans += max(a[i] - c, 0);
    cout << ans << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MOD = 998244353;
void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    i64 cnt = 0, now = 0, ans = 0;
    for (int i = n - 1; i >= 0; --i) {
        if (a[i] == 3) {
            cnt++;
            now = (now + 1) % MOD;
        } else if (a[i] == 2) {
            now = (now * 2) % MOD;
        } else {
            ans = (ans + now - cnt+MOD) % MOD;
           
    }
    cout << ans%MOD<< endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

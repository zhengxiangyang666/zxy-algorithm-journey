#include<bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MOD = 9982443;
int get(i64 x) {
    int pos = -1;
    while (x) {
        ++pos;
        x >>= 1;
    }
    return pos;
}
void solve() {
    int n;
    cin >> n;
    vector<i64> a(n);
    i64 x = 0;
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        x ^= a[i];
        if (a[i]) cnt++;
    }
    if (cnt <= 1) {
        cout << 0 << endl;
        return;
    }
    if (x == 0) {
        cout << 1 << endl;
        return;
    }
    int pos = get(x);
    int ans = 0;
    for (int i = 0; i < n; i++) {
        if ((a[i] >> pos) & 1LL) ans++;
    }
    cout << ans % MOD << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

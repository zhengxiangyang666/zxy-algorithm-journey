#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    i64 x;
    cin >> x;
    if (x & 1) {
        cout << -1 << '\n';
        return;
    }
    i64 c = x >> 1;
    if (c & x) {
        cout << -1 << '\n';
        return;
    }
    cout << c << ' ' << (c ^ x) << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

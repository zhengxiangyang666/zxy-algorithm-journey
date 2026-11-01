#include <bits/stdc++.h>
using namespace std;
void solve() {
    ll n, x;
    cin >> n >> x;
    int bits = __builtin_popcountll(x);
    if (x > 1) {
        if (n <= bits) {
            cout << x;
        } else {
            if ((n - bits) % 2 == 0) {
                cout << x + n - bits;
            } else {
                cout << x + n - bits + 1;
            }
        }
    } else if (x == 1) {
        if (n % 2 == 1) {
            cout << n;
        } else {
            cout << n + 3;
        }
    } else { // x == 0
        if (n == 1) {
            cout << -1;
        } else if (n % 2 == 0) {
            cout << n;
        } else {
            cout << n + 3;
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
        cout << '\n';
    }
    return 0;
}

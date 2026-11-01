#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int highest_bit(ll x) {
    int res = -1;
    while (x) {
        res++;
        x >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll n, l, r, k;
        cin >> n >> l >> r >> k;
        if (n % 2 == 1) {
            cout << l << '\n';
        } else {
            if (n == 2) {
                cout << "-1\n";
            } else {
                int b = highest_bit(l); // l >= 1
                ll cand = 1LL << (b + 1);
                if (cand <= r) {
                    if (k <= n - 2) cout << l << '\n';
                    else cout << cand << '\n';
                } else {
                    cout << "-1\n";
                }
            }
        }
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    i64 kmax;
    cin >> n >> kmax;
    string s, t;
    cin >> s >> t;

    vector<int> to(n);
    int q = 0;
    for (int r = n - 1, l = r; r >= 0; --r) {
        while (s[l] != t[r] || l > r) {
            --l;
            if (l < 0) {
                cout << -1 << '\n';
                return;
            }
        }
        to[r] = l;
        q = max(q, r - to[r]);
    }

    if (q > kmax) {
        cout << -1 << '\n';
        return;
    }

    cout << q << '\n';
    while (q--) {
        for (int i = n - 1; i >= 0; --i) {
            if (i != to[i]) {
                s[to[i] + 1] = s[to[i]];
                ++to[i];
            }
        }
        cout << s << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}

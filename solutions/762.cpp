#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

bool check(i64 u, i64 v) {
    if (u > v) return false;
    int carry = 0;
    for (int i = 0; i < 63; ++i) {
        if ((u >> i) & 1) ++carry;
        if ((v >> i) & 1) {
            --carry;
            if (carry < 0) return false;
        }
    }
    return true;
}

void solve() {
    int q;
    cin >> q;
    while (q--) {
        i64 u, v;
        cin >> u >> v;
        cout << (check(u, v) ? "YES" : "NO") << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

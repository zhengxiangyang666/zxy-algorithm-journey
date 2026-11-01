#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 a, b, r;
    cin >> a >> b >> r;

    if (a > b) swap(a, b);

    i64 x = 0;
    bool first = true;

    for (int i = 60; i >= 0; --i) {
        i64 bitA = (a >> i) & 1;
        i64 bitB = (b >> i) & 1;

        if (bitA == bitB) continue;

        if (first) {
            first = false;
            continue;
        }

        if (bitA == 0 && (x + (1LL << i)) <= r) {
            x += (1LL << i);
            a ^= (1LL << i);
            b ^= (1LL << i);
        }
    }

    cout << b - a << '\n';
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

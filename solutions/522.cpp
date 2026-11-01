#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
i64 ask(i64 r, i64 c) {
    cout << "? " << r << ' ' << c << endl;
    i64 d;
    cin >> d;
    return d;
}
void solve() {
    i64 n, m;
    cin >> n >> m;
    i64 d = ask(1, 1);
    i64 x = min(m, d + 1);
    i64 y = min(n, d + 1);
    i64 a = ask(1, x);
    i64 b = ask(y, 1);
    i64 r, c;
    if (a == d) {
        r = d + 1;
        c = b + 1;
    } else {
        r = a + 1;
        c = d + 1;
    }
    cout << "! " << r << ' ' << c << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

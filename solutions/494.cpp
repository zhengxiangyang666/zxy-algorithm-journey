#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
bool check(i64 l1, i64 r1, i64 l2, i64 r2) {
    return max(l1, l2) <= min(r1, r2);
}
i64 getDays(i64 h, i64 a, i64 b) {
    if (h <= a) return 1;
    return (h - a + (a - b) - 1) / (a - b) + 1;
}
void solve() {
    i64 q;
    cin >> q;
    i64 L = -1, R = 4e18;
    while (q--) {
        i64 opt;
        cin >> opt;
        if (opt == 1) {
            i64 a, b, n;
            cin >> a >> b >> n;
            i64 lnew, rnew;
            if (n == 1) { lnew = 1; rnew = a; }
            else { lnew = (a - b) * (n - 2) + a + 1; rnew = (a - b) * (n - 1) + a; }
            if (check(L, R, lnew, rnew)) {
                L = max(L, lnew);
                R = min(R, rnew);
                cout << "1 ";
            } else cout << "0 ";
        } else {
            i64 a, b;
            cin >> a >> b;
            i64 tL = getDays(L, a, b);
            i64 tR = getDays(R, a, b);
            if (tL == tR) cout << tL << ' ';
            else {
                i64 c = tL + 1;
                i64 lnew, rnew;
                if (c == 1) { lnew = 1; rnew = a; }
                else { lnew = (a - b) * (c - 2) + a + 1; rnew = (a - b) * (c - 1) + a; }
                if (check(L, R, lnew, rnew)) cout << "-1 ";
                else cout << tL << ' ';
            }
        }
    }
    cout << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 T;
    cin >> T;
    while (T--) solve();
    return 0;
}

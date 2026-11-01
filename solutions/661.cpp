#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int BIT = 31;
int n;
void solve() {
    int x, y;
    cin >> x >> y;
    int p = x, q = y;
    int cur = x & y;
    if (cur == 0) {
        cout << x << ' ' << y << '\n';   
        return;
    }
    int ans = 1e9;
    int best_p = x, best_q = y;          
    for (int i = BIT; i >= 0; i--) {
        if ((cur & (1 << i)) == 0) continue;


        int p1 = ((x >> i) << i) + (1 << i), q1 = y;                     
        int p2 = x, q2 = ((y >> i) << i) + (1 << i);                     
        int p3 = (x >> i) << i, q3 = ((y >> i) << i) - 1;              
        int p4 = ((x >> i) << i) - 1, q4 = (y >> i) << i;              
        if ((p1 & q1) == 0) {
            int d1 = abs(p1 - x) + abs(q1 - y);
            if (d1 < ans) ans = d1, best_p = p1, best_q = q1;
        }
        if ((p2 & q2) == 0) {
            int d2 = abs(p2 - x) + abs(q2 - y);
            if (d2 < ans) ans = d2, best_p = p2, best_q = q2;
        }
        if ((p3 & q3) == 0) {
            int d3 = abs(p3 - x) + abs(q3 - y);
            if (d3 < ans) ans = d3, best_p = p3, best_q = q3;
        }
        if ((p4 & q4) == 0) {
            int d4 = abs(p4 - x) + abs(q4 - y);
            if (d4 < ans) ans = d4, best_p = p4, best_q = q4;
        }
    }
    cout << best_p << ' ' << best_q << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

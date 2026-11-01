#include<bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MOD = 998244353;
i64 qpow(i64 a, i64 e) {
    i64 res = 1;
    while (e) {
        if (e & 1) res = res * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return res;
}
void solve() {
    i64 n, m, r, c;
    cin >> n >> m >> r >> c;
    i64 card = (r - 1) * m + (c - 1) * n - (r - 1) * (c - 1);
    cout << qpow(2, card) << endl;
    
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

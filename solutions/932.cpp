#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 l, r;
    cin >> l >> r;

    i64 ans = 1, nwl = 0, nwr = 0, fst = -1;
    for (int i = 60; i >= 0; --i) {
        if ((l >> i) & 1) nwl |= (1LL << i);
        if ((r >> i) & 1) nwr |= (1LL << i);
        if (fst == -1) {
            if (nwl != nwr) {
                fst = nwr;
                if (fst - l == r - fst + 1) ans <<= 1;
            }
            continue; 
        }
        i64 len = (1LL << (i + 1));
        if ((fst - l) % len == 0 && (r - fst + 1) % len == 0) {
            ans <<= 1;
        }
    }
    --ans;
    cout << ans << endl;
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

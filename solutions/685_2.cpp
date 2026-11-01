#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];

    int need = -1;
    for (int i = 0; i < n; ++i) {
        if (a[i] == 0 && b[i] == 0) continue;

        i64 g = gcd(a[i], b[i]);
        i64 x = a[i] / g;
        i64 y = b[i] / g;

        int type;
        if ((x & 1) && (y & 1)) type = 0;
        else if ((x & 1) && !(y & 1)) type = 1;
        else type = 2;

        if (need == -1) need = type;
        else if (need != type) {
            cout << "NO" << endl;
            return;
        }
    }
    cout << "YES" << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

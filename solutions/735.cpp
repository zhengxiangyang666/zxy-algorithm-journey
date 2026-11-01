#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n + 1, 0), b(n + 1, 0);
    i64 sa = 0, sb = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        sa ^= a[i];
    }
    for (int i = 1; i <= n; ++i) {
        cin >> b[i];
        sb ^= b[i];
    }
    sort(a.begin() + 1, a.end());
    sort(b.begin() + 1, b.end());
    if (a == b) {
        cout << "YES" << endl;
        return;
    }
    i64 x = sa ^ sb;
    for (int i = 1; i <= n; ++i) {
        if (a[i] == x) {
            for (int j = 1; j < i; ++j) a[j] ^= a[i];
            for (int j = i + 1; j <= n; ++j) a[j] ^= a[i];
            sort(a.begin() + 1, a.end());
            if (a == b) {
                cout << "YES" << endl;
            } else {
                cout << "NO" << endl;
            }
            return;
        }
    }
    cout << "NO" << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

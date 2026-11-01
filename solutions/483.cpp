#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n;
    cin >> n;
    vector<int> p(n + 1);
    int r = 1;
    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        if (p[i] == n) r = i;
    }
    if (r == 1) {
        for (int i = 1; i <= n; i++) {
            if (p[i] == n - 1) r = i;
        }
    }
    if (r != n) r--;
    int l = r;
    for (int i = r - 1; i >= 1; i--) {
        if (p[i] > p[1]) l = i;
        else break;
    }
    for (int i = r + 1; i <= n; i++) cout << p[i] << ' ';
    for (int i = r; i >= l; i--) cout << p[i] << ' ';
    for (int i = 1; i < l; i++) cout << p[i] << ' ';
    cout << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

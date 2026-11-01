#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(m);
    for (int i = 0; i < m; i++) cin >> a[i];
    if (n % k == 0) {
        int times = n / k;
        for (int i = 0; i < m; i++) {
            if (a[i] > times) {
                cout << "NO" << endl;
                return;
            }
        }
        cout << "YES" << endl;
    }
    else {
        int left = n % k;
        int times = n / k;
        for (int i = 0; i < m; i++) {
            if (a[i] > times + 1) {
                cout << "NO" << endl;
                return;
            }
            if (a[i] == times + 1) {
                left--;
            }
            if (left < 0) {
                cout << "NO" << endl;
                return;
            }
        }
        cout << "YES" << endl;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n, -1000);
    int cnt = -1;
    for (int i = 1; i <= n; ++i) {
        if (i * (i + 1) / 2 == k) {
            cnt = i;
            break;
        }
    }
    if (cnt != -1) {
        for (int i = 0; i < cnt; ++i) a[i] = 1;
    } else {
        int i = 1;
        while (i * (i + 1) / 2 <= k) ++i;
        for (int j = 0; j < i - 1; ++j) a[j] = 2;
        a[i - 1] = -1 - 2 * (i * (i + 1) / 2 - k - 1);
    }
    for (int i = 0; i < n; ++i) {
        cout << a[i] << ' ';
    }
    cout << endl;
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

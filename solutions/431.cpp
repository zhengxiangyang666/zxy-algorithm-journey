#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n), flag(n, 0);
    for (int i = 0; i < n; ++i) cin >> a[i];

    int now = n - 1;
    while (k && !flag[now]) {
        flag[now] = 1;
        if (a[now] > n) {
            cout << "No" << endl;
            return;
        }
        now = (now - a[now] + n) % n;
        --k;
    }
    cout << "Yes" << endl;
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

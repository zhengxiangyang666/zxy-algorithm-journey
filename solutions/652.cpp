#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    int flag = 0;
    i64 ans = 0;
    int i = 0;
    while (i < n) {
        if (a[i] == 0) {
            flag = 0;
        } else if (a[i] <= 2) {
            if (flag == 1) {
                flag = 0;
            } else {
                ++ans;
                flag = 1;
            }
        } else if (a[i] <= 4) {
            if (flag == 1) {
                ++ans;
                flag = 2;
            } else if (flag == 2) {
                ++ans;
                flag = 1;
            } else {
                ++ans;
                flag = 0;
            }
        } else {
            ++ans;
            flag = 0;
        }
        ++i;
    }
    cout << ans << '\n';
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

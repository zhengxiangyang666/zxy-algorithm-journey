#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    cout << "1 1" << endl;
    int cnt1;
    cin >> cnt1;
    cout << "1 10" << endl;
    int cnt10;
    cin >> cnt10;
    cout << "1 11" << endl;
    int cnt11;
    cin >> cnt11;
    cout << "0 " << n << ' ' << (cnt1 != cnt10 + cnt11) << endl;
    int res;
    cin >> res;
    if (res == -1) exit(0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

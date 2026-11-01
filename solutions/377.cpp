#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<int> pos;
    int sign = 1; // 1表示期望正数，-1表示期望负数
    for (int i = n - 1; i >= 0; --i) {
        if (a[i] * sign > 0) {
            pos.push_back(i + 1);
            sign = -sign;
        }
    }

    cout << pos.size() << '\n';
    for (int i = 0; i < (int)pos.size(); ++i) {
        cout << pos[i] << (i + 1 == pos.size() ? '\n' : ' ');
    }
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

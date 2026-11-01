#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n + 2), b(n + 2), s(n + 2), diff(n + 2), extra(n + 2);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];
    for (int i = 1; i <= n; i++) s[i] = s[i - 1] + b[i];

    for (int i = 1; i <= n; i++) {
        int pos = lower_bound(s.begin() + i, s.begin() + n + 1, a[i] + s[i - 1]) - s.begin();
        diff[i]++;
        diff[pos]--;
        extra[pos] += a[i] - (s[pos - 1] - s[i - 1]);
    }

    for (int i = 1; i <= n; i++) diff[i] += diff[i - 1];

    for (int i = 1; i <= n; i++) {
        cout << extra[i] + diff[i] * b[i] << (i == n ? '\n' : ' ');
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

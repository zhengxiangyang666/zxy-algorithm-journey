#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    i64 m;
    cin >> n >> m;
    vector<i64> a(n);
    i64 total = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        total += a[i];
    }
    sort(a.begin(), a.end());

    int l = 0, r = n - 1, k = 0;
    while (l < r) {
        if (a[l] + a[r] <= m) {
            l++, r--;   // 两者可共存
        } else {
            k++, r--;   // a[r] 太大，只能丢弃
        }
    }

    cout << total + 1 + k << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

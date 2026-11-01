#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<int> sum(n + 2, 0);
    unordered_map<int, int> mp;

    for (int i = n; i >= 1; --i) {
        mp[a[i]]++;
        sum[i] = sum[i + 1] + (mp[a[i]] == 1);
    }

    i64 ans = 0;
    mp.clear();
    for (int i = 1; i <= n; ++i) {
        mp[a[i]]++;
        if (mp[a[i]] == 1) ans += sum[i];
    }

    cout << ans << endl;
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

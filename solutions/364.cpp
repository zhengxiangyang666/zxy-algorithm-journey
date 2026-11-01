#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    map<pair<int, int>, int> mp1, mp2, mp3; // 分别对应 (前两个相同), (第一第三相同), (后两个相同)
    map<tuple<int, int, int>, int> mp4;      // 完整三元组

    i64 ans = 0;
    for (int i = 0; i + 2 < n; ++i) {
        int x = a[i], y = a[i+1], z = a[i+2];

        ans += mp1[{x, y}]++;
        ans += mp2[{x, z}]++;
        ans += mp3[{y, z}]++;
        ans -= 3 * mp4[{x, y, z}]++;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

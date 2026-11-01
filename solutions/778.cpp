#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> cnt(n * 3 + 5, 0);
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        cnt[x]++;
    }

    int combo = 0, ans = 0;
    for (int i = 1; i <= n * 3; ++i) {
        if (cnt[i] > k) {
            ++combo;
            cnt[i + 1] += cnt[i] - 1;
            cnt[i] = 1;
        } else {
            ans = max(ans, combo);
            combo = 0;
        }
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

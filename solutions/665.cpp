#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, d, k;
    cin >> n >> d >> k;

    int m = n - d + 1;
    vector<int> diff(m + 3, 0);

    for (int i = 0; i < k; ++i) {
        int l, r;
        cin >> l >> r;
        int L = max(1, l - d + 1);
        if (L <= m) {
            diff[L] += 1;
            if (r + 1 <= m) diff[r + 1] -= 1;
        }
    }

    vector<int> cnt(m + 1, 0);
    int cur = 0;
    for (int i = 1; i <= m; ++i) {
        cur += diff[i];
        cnt[i] = cur;
    }

    int maxVal = -1, minVal = 1e9;
    int brother = 1, mother = 1;

    for (int i = 1; i <= m; ++i) {
        if (cnt[i] > maxVal) {
            maxVal = cnt[i];
            brother = i;
        }
        if (cnt[i] < minVal) {
            minVal = cnt[i];
            mother = i;
        }
    }

    cout << brother << ' ' << mother << '\n';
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

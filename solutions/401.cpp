#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k;
    cin >> n >> k;

    vector<int> cnt(k);
    int q = n / k, rem = n % k;
    for (int i = 0; i < k; ++i) {
        cnt[i] = q + (i < rem);
    }

    vector<int> p(n);
    int cur = 1;

    for (int r = 0; r < k; ++r) {
        int c = cnt[r];
        if (r % 2 == 0) {
            for (int i = 0; i < c; ++i) {
                p[r + i * k] = cur + i;
            }
        } else {
            for (int i = 0; i < c; ++i) {
                p[r + i * k] = cur + (c - 1 - i);
            }
        }
        cur += c;
    }

    for (int i = 0; i < n; ++i) {
        cout << p[i] << (i + 1 == n ? '\n' : ' ');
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

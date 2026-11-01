#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> cnt(2 * n + 5, 0);
    cnt[0] = 1;

    i64 bad = 0;
    int pre = 0;
    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        pre ^= x;

        for (int j = 0; j * j <= 2 * n; ++j) {
            int sq = j * j;
            int need = pre ^ sq;
            if (need <= 2 * n) {
                bad += cnt[need];
            }
        }
        ++cnt[pre];
    }

    i64 total = 1LL * n * (n + 1) / 2;
    cout << total - bad << endl;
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

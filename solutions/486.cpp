#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXV = 1000000;
int cnt[MAXV + 5];

void solve() {
    int n;
    cin >> n;
    vector<int> vals;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if (!cnt[x]) vals.push_back(x);
        cnt[x]++;
    }

    i64 ans = 0;
    for (int x : vals) {
        if (cnt[x] >= 3) {
            ans += 1LL * cnt[x] * (cnt[x] - 1) * (cnt[x] - 2);
        }
    }

    for (int x : vals) {
        int maxB = sqrt(MAXV / x);
        for (int b = 2; b <= maxB; ++b) {
            if (cnt[x * b] && cnt[x * b * b]) {
                ans += 1LL * cnt[x] * cnt[x * b] * cnt[x * b * b];
            }
        }
    }

    cout << ans << endl;

    for (int x : vals) cnt[x] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 100005;
const int MAXS = 6561;
const int pow3[9] = {1, 3, 9, 27, 81, 243, 729, 2187, 6561};
int n;
int a[MAXN];
int sum[MAXN];
int cnt[MAXS];
int now[8];
int d[8];
bool cmp(const int now[8], const int d[8]) {
    for (int i = 0; i < 8; ++i) {
        if (now[i] < d[i]) return false;
    }
    return true;
}
void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        --a[i];
        int add = (sum[i - 1] / pow3[a[i]] % 3 == 2) ? -2 : 1;
        sum[i] = sum[i - 1] + add * pow3[a[i]];
    }

    i64 ans = 0;

    for (int s = 0; s < 729; ++s) {
        for (int i = 0; i < 8; ++i) d[i] = 0;
        for (int i = 0; i < 6; ++i) {
            for (int j = 0; j <= 2; ++j) {
                d[i + j] += s / pow3[i] % 3;
            }
        }

        for (int i = 0; i < MAXS; ++i) cnt[i] = 0;
        for (int i = 0; i < 8; ++i) now[i] = 0;

        for (int i = 1, j = 0; i <= n; ++i) {
            ++now[a[i]];
            while (j < i && cmp(now, d)) {
                ++cnt[sum[j]];
                ++j;
                --now[a[j]];
            }
            int t = 0;
            for (int k = 7; k >= 0; --k) {
                t = t * 3 + ((sum[i] / pow3[k] - d[k]) % 3 + 3) % 3;
            }
            ans += cnt[t];
        }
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

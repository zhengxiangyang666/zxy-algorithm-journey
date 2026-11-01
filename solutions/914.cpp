#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int n;
vector<i64> a, lg;
vector<vector<i64>> st;

i64 qgcd(int l, int r) {
    int k = lg[r - l + 1];
    return __gcd(st[k][l], st[k][r - (1 << k) + 1]);
}

void solve() {
    cin >> n;
    a.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];

    lg.assign(n + 1, 0);
    for (int i = 2; i <= n; i++) lg[i] = lg[i >> 1] + 1;

    st.assign(lg[n] + 1, vector<i64>(n + 1, 0));
    for (int i = 1; i <= n; i++) st[0][i] = a[i];
    for (int k = 1; k <= lg[n]; k++)
        for (int i = 1; i + (1 << k) - 1 <= n; i++)
            st[k][i] = __gcd(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);

    __int128 ans = 0;
    for (int l = 1; l <= n; l++) {
        if (qgcd(l, n) == a[l]) continue;

        int lo = l, hi = n, pos = -1;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            if (qgcd(l, mid) < a[l]) {
                pos = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        i64 r = a[pos] % a[l];
        ans += (__int128)min(r, a[l] - r) * (n - pos + 1);
    }

    string s;
    do {
        s += char('0' + (int)(ans % 10));
        ans /= 10;
    } while (ans > 0);
    reverse(s.begin(), s.end());
    cout << s << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

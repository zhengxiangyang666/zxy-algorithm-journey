#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    string s;
    cin >> n >> s;

    vector<i64> pref(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        pref[i] = pref[i - 1] + (s[i - 1] == '1' ? 1 : -1);
    }

    sort(pref.begin(), pref.end());

    i64 sum = 0;
    for (int i = 0; i <= n; ++i) {
        sum += pref[i] * (2LL * i - n);
    }

    i64 ans = (sum + 1LL * n * (n + 1) * (n + 2) / 6) / 2;
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

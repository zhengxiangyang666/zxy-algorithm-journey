#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k;
    string s;
    cin >> n >> k >> s;
    s = " " + s;

    vector<int> l(k + 1), r(k + 1);
    for (int i = 1; i <= k; ++i) cin >> l[i];
    for (int i = 1; i <= k; ++i) cin >> r[i];

    vector<int> diff(n + 2, 0);
    int q;
    cin >> q;
    while (q--) {
        int x;
        cin >> x;
        int i = lower_bound(r.begin() + 1, r.end(), x) - r.begin();
        int a = min(x, l[i] + r[i] - x);
        int b = max(x, l[i] + r[i] - x);
        diff[a]++;
        diff[b + 1]--;
    }

    string ans = s;
    int sum = 0;
    for (int i = 1; i <= k; ++i) {
        for (int j = l[i]; j <= r[i]; ++j) {
            sum += diff[j];
            if (sum & 1) {
                ans[j] = s[l[i] + r[i] - j];
            }
        }
    }

    cout << ans.substr(1) << '\n';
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

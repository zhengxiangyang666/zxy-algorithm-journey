#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MOD = 1e9 + 7;
const int MAXN = 200005;
int m2[MAXN];
void get2() {
    m2[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        m2[i] = (m2[i - 1] * 2LL) % MOD;
    }
}
void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    map<int, int> cnt;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        cnt[a[i]]++;
    }
    int d = cnt.size();
    int ell = 0;
    bool has_neg = (cnt.find(-1) != cnt.end());

    if (has_neg) {
        for (auto &p : cnt) {
            int v = p.first;
            if (v == -1) continue;
            if (cnt.find(v + 1) != cnt.end()) ell++;
        }
    }
    i64 ans;
    if (!has_neg) {
        ans = m2[n - d];
    } else {
        ans = 1LL * m2[n - d] * (ell + 1) % MOD;
    }
    cout << ans << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    get2();
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n;
    cin >> n;
    vector<i64> a(n); 
    for (int i = 0; i < n; ++i) cin >> a[i];
    sort(a.begin(), a.end());
    bool ok = true;
    for (int i = 1; i < n; ++i) {
        if (a[i] == a[i - 1]) {
            ok = false;
            break;
        }
    }
    if (!ok) {
        cout << "NO\n";
        return;
    }
    for (int k = 2; k <= n / 2; ++k) {
        vector<int> cnt(k, 0);
        for (int i = 0; i < n; ++i) {
            cnt[a[i] % k]++;  
        }
        bool both = true;
        for (int r = 0; r < k; ++r) {
            if (cnt[r] < 2) {
                both = false;
                break;
            }
        }
        if (both) {
            ok = false;
            break;
        }
    }
    cout << (ok ? "YES" : "NO") << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

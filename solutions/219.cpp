#include <bits/stdc++.h>
using namespace std;
void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    int p;
    cin >> p;
    --p;
    int x = a[p];
    
    int L = 0;
    for (int i = p - 1; i >= 0; --i) {
        if (a[i] != x &&  a[i + 1] == x) ++L;
    }
    int R = 0;
    for (int i = p + 1; i < n; ++i) {
        if (a[i] != x &&  a[i - 1] == x) ++R;
    }
    int mx = max(L, R);
    int ans = 2 * mx;
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

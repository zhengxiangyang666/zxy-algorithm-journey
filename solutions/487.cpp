#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;
    int l = 0, r = 0;
    vector<int> a;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if (x == -1) l++;
        else if (x == -2) r++;
        else a.push_back(x);
    }
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    int k = a.size();
    int ans = max(min(l + k, m), min(r + k, m));
    for (int i = 0; i < k; ++i) {
        int left = min(i + l, a[i] - 1);
        int right = min(k - i - 1 + r, m - a[i]);
        ans = max(ans, left + right + 1);
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

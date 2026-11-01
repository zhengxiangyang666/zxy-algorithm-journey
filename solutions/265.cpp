#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
    int n, h;
    cin >> n >> h;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    
    vector<ll> cnt(n, 0);
    // 计算每个位置的单排水口排水量
    for (int i = 0; i < n; ++i) {
        ll sum = 0;
        int cur = a[i];
        // 向左扫（包括 i）
        for (int j = i; j >= 0; --j) {
            cur = max(cur, a[j]);
            sum += h - cur;
        }
        cur = a[i];
        // 向右扫（不包括 i）
        for (int j = i + 1; j < n; ++j) {
            cur = max(cur, a[j]);
            sum += h - cur;
        }
        cnt[i] = sum;
    }
    
    ll best = 0;
    for (int i = 0; i < n; ++i) {
        int arg = i;
        int mx = a[i];
        for (int j = i + 1; j < n; ++j) {
            if (a[j] > mx) {
                mx = a[j];
                arg = j;
            }
            best = max(best, cnt[i] + cnt[j] - cnt[arg]);
        }
    }
    cout << best << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

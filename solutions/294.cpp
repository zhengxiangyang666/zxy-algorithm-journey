#include <bits/stdc++.h>
using namespace std;
using i64 = long long;       
const i64 INF = 1e13;          
void solve() {
    int n;
    i64 k;
    cin >> n >> k;
    string s;
    cin >> s;
    vector<i64> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i
    int last_zero = -1;
    for (int i = 0; i < n; ++i) {
        if (s[i] == '0') {
            last_zero = i;
            a[i] = -INF;
        }
    }
    i64 mx = a[0];
    i64 cur = a[0];
    for (int i = 1; i < n; ++i) {
        cur = max(cur, 0LL) + a[i];
        mx = max(mx, cur);
    }

    if (mx > k) {
        cout << "No\n";
        return;
    }
    if (last_zero == -1 && mx != k) {
        cout << "No\n";
        return;
    }
    if (last_zero != -1) {
        i64 left_best = 0, right_best = 0;
        i64 sum = 
        for (int i = last_zero - 1; i >= 0; --i) {
            sum += a[i];
            left_best = max(left_best, sum);
        }
        sum = 0;
        for (int i = last_zero + 1; i < n; ++i) {
            sum += a[i];
            right_best = max(right_best, sum);
        }
        a[last_zero] = k - left_best - right_best;
    }
    cout << "Yes\n";
    for (int i = 0; i < n; ++i) {
        cout << a[i] << " \n"[i == n-1];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

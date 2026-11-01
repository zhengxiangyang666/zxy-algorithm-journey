#include<bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m, d;
    cin >> n >> m >> d;
    vector<int> a(n+1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    priority_queue<int> q;
    i64 ans = 0, sum = 0;
    int tot = 0;
    for (int i = 1; i <= n; i++) {
        if (a[i] <= 0) continue;
        if (tot < m) {
            tot++;
            q.push(-a[i]);
            sum += a[i];
        } else if ( -q.top() < a[i]) { 
            sum += q.top();
            q.pop();
            sum += a[i];
            q.push(-a[i]);
        }
        ans = max(ans, sum - 1LL * d * i);
    }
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

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n;
    cin >> n;
    vector<i64> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int T = n; T <= n + 30; T++) {
        priority_queue<i64> q;
        for (int i = 1; i <= n; i++) q.push(a[i]);
        for (int y = T - 1; y >= 0 && !q.empty(); y--) {
            i64 x = q.top(); q.pop();
            if (y >= 30) continue;
            i64 pw = 1LL << y;
            if (x >= pw * 2) { q.push(x); break; }
            if (x > pw) q.push(x - pw);
        }
        if (q.empty()) { cout << T << '\n'; return; }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

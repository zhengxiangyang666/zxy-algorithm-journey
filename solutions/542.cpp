#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<i64> s(n + 1);
    for (int i = 1; i <= n; ++i) cin >> s[i];
    priority_queue<i64> l;
    priority_queue<i64> r;
    i64 cnt = 0;
    int ans = 0;
    for (int i = m; i > 1; --i) {
        cnt += s[i];
        l.push(s[i]);
        if (cnt > 0) {
            cnt -= l.top() * 2;
            l.pop();
            ans++;
        }
    }
    cnt = 0;
    for (int i = m + 1; i <= n; ++i) {
        cnt += s[i];
        if (s[i] < 0) r.push(-s[i]);
        if (cnt < 0) {
            cnt += r.top() * 2;
            r.pop();
            ans++;
        }
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

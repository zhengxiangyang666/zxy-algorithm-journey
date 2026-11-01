#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using i64 = long long;

void solve() {
    i64 a, c;
    int b;
    cin >> a >> b >> c;
    vector<i64> dis(b, (i64)4e18);
    priority_queue<i64> q;
    dis[a % b] = a;
    q.push(-a);
    while (!q.empty()) {
        i64 x = -q.top(); q.pop();
        for (int i = 0; i <= b; i++) {
            i64 num = (x + (i64)i * b) ^ b;
            int r = (int)(num % b);
            if (dis[r] > num) {
                dis[r] = num;
                q.push(-num);
            }
        }
    }
    cout << (dis[c % b] <= c ? "YES" : "NO") << endl;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t; cin >> t;
    while (t--) solve();
    return 0;
}

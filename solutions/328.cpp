#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstring>

using namespace std;
using i64 = long long;

string a, b, c;
int memo[2005][2005];

int f(int i, int cur1, int cur2, int l3) {
    if (i == l3) return 0;
    if (memo[cur1][cur2] != -1) return memo[cur1][cur2];
    int res = 1e9;
    if (cur1 < (int)a.size()) {
        int cost = (c[i] != a[cur1]) ? 1 : 0;
        res = min(res, cost + f(i + 1, cur1 + 1, cur2, l3));
    }
    if (cur2 < (int)b.size()) {
        int cost = (c[i] != b[cur2]) ? 1 : 0;
        res = min(res, cost + f(i + 1, cur1, cur2 + 1, l3));
    }
    return memo[cur1][cur2] = res;
}

void solve() {
    cin >> a >> b >> c;
    int l1 = a.size(), l2 = b.size(), l3 = l1 + l2;
    memset(memo, -1, sizeof(memo));
    int ans = f(0, 0, 0, l3);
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

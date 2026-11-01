#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 n;
    cin >> n;
    i64 ans = 0;
    for (i64 i = 2; i <= n; ++i) {
        for (i64 j = i + i; j <= n; j += i) {
            ans += j / i;
        }
    }
    cout << ans * 4 << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

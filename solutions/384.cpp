#include <bits/stdc++.h>
using namespace std;

void solve() {
    int a, b, c;
    cin >> a >> b >> c;
    if (c != a + 1) {
        cout << -1 << '\n';
        return;
    }
    if (a == 0) {
        cout << b << '\n';
        return;
    }

    int ans = 0;
    int cur = 1;
    while (a > cur) {
        a -= cur;
        cur <<= 1;
        ans++;
    }
    int height = ans + 1;
    int f = cur - a;
    int z = a * 2 + (cur - a);

    if (b == 0) {
        cout << height << '\n';
        return;
    }

    b -= f;
    if (b <= 0) {
        cout << height << '\n';
        return;
    }

    cout << height + (b + z - 1) / z << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int ask(int x, int y) {
    cout << "? " << x << " " << y << endl;
    int res;
    cin >> res;
    return res;
}

int solve() {
    int n;
    cin >> n;
    for (int i = 2; i <= n; i += 2) {
        if (ask(i, i - 1) != ask(i - 1, i)) {
            int ref;
            if (i != 2) ref = 1;
            else ref = n;
            if (ask(i, ref) != ask(ref, i)) return i;
            else return i - 1;
        }
    }
    return n;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int ans = solve();
        cout << "! " << ans << endl;
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 findMax(int n) {
    i64 ans = 0;
    for (int i = n - 1; i >= 0; --i) {
        cout << "Q " << ans + (1LL << i) << endl;
        int t;
        cin >> t;
        if (t) ans += (1LL << i);
    }
    return ans;
}

void solve() {
    int n;
    cin >> n;
    cout << 0 << endl;

    cout << "I 0" << endl;
    int res;
    cin >> res;

    i64 all = (1LL << n) - 1;

    if (res == 1) {
        cout << "I " << all << endl;
        cin >> res;
        i64 c = findMax(n);
        cout << "A 1 " << c << endl;
        return;
    }

    i64 c = findMax(n);

    if (c == all) {
        cout << "I " << (c ^ 1) << endl;
        cin >> res;
        cout << "Q 1" << endl;
        int t;
        cin >> t;
        if (t == 2) cout << "A 3 " << c << endl;
        else cout << "A 2 " << c << endl;
        return;
    }

    cout << "I " << all << endl;
    cin >> res;
    cout << "Q " << all << endl;
    int t;
    cin >> t;
    if (t) cout << "A 2 " << c << endl;
    else cout << "A 3 " << c << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

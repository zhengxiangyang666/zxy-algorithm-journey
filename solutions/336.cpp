#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
int a[MAXN], pos[MAXN];

void solve() {
    int n;
    string s;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        pos[a[i]] = i;
    }
    cin >> s;
    s = " " + s;

    if (s[1] == '1' || s[n] == '1' || s[pos[1]] == '1' || s[pos[n]] == '1') {
        cout << -1 << endl;
        return;
    }

    cout << 5 << endl;
    cout << 1 << ' ' << pos[n] << endl;
    cout << 1 << ' ' << pos[1] << endl;
    cout << pos[n] << ' ' << n << endl;
    cout << pos[1] << ' ' << n << endl;
    cout << min(pos[1], pos[n]) << ' ' << max(pos[1], pos[n]) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}

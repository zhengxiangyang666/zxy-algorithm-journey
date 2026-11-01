#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1), b(n + 1), c(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];

    int suma = 0, sumb = 0, s = 0;
    for (int i = 1; i <= n; ++i) {
        if (a[i] > b[i]) suma += a[i];
        else if (a[i] < b[i]) sumb += b[i];
        else if (a[i] != 0) c[++s] = a[i];
    }

    for (int i = 1; i <= s; ++i) {
        if (suma >= sumb) {
            if (c[i] == 1) sumb++;
            else suma--;
        } else {
            if (c[i] == 1) suma++;
            else sumb--;
        }
    }

    cout << min(suma, sumb) << endl;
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

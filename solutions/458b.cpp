#include <bits/stdc++.h>
using namespace std;
int calculate(int x, int d) {
    return (x + d - 1) / d;
}
void solve() {
    int n, m, d;
    cin >> n >> m >> d;
    vector<int> a(m + 2);
    for (int i = 1; i <= m; ++i) cin >> a[i];
    sort(a.begin() + 1, a.begin() + m + 1);
    a[0] = 1;
    a[m + 1] = n;

    int sum = 1;
    for (int i = 1; i <= m; ++i)
        sum += calculate(a[i] - a[i - 1], d);
    sum += (n - a[m]) / d;

    int cnt = 0;
    for (int i = 1; i <= m; ++i) {
        int x, y;
        if (i == m) {
            x = (n - a[m - 1]) / d;
            y = calculate(a[m] - a[m - 1], d) + (n - a[m]) / d;
        } else {
            x = calculate(a[i + 1] - a[i - 1], d);
            y = calculate(a[i + 1] - a[i], d) + calculate(a[i] - a[i - 1], d);
        }
        if (x < y) cnt++;
    }
    if (cnt == 0)
        cout << sum << ' ' << m << '\n';
    else
        cout << sum - 1 << ' ' << cnt << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}

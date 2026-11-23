#include <bits/stdc++.h>
using namespace std;
typedef long long i64;

void solve()
{
    int n, a, b;
    cin >> n >> a >> b;
    i64 ans = 0;
    for (int i = 1; i <= n; i++)
        ans += (i64)i * (i + 1) / 2;
    for (int m = n - 1; m > 0; m -= 2)
        ans += (i64)m * (m + 1) / 2;
    i64 del = 0;
    for (int k = 1; k <= a; k++)
        del += min(b - 1, a - k) - max(0, b - k) + 1;
    for (int k = 1; k <= min(a, n - a); k++)
        del += min(b - 1, a - k) - max(0, b - k) + 1;
    cout << ans - del << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}

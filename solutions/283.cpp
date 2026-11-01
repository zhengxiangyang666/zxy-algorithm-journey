#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 2e5 + 5;

i64 gcd(i64 a, i64 b) { return b ? gcd(b, a % b) : a; }

int main() {
    int n; scanf("%d", &n);
    vector<i64> a(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);

    vector<i64> g(n + 2), g2(n + 2);
    g[1] = a[1];
    for (int i = 2; i <= n; ++i) g[i] = gcd(a[i], g[i - 1]);

    g2[n] = a[n];
    for (int i = n - 1; i >= 1; --i) g2[i] = gcd(a[i], g2[i + 1]);

    i64 res = 0;
    for (int i = 2; i < n; ++i) res += min(g[i], g2[i]);
    res += min(g[n], g2[1]);
    printf("%lld\n", res);
    return 0;
}

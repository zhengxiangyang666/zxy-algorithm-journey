#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000010;

int n;
int a[MAXN], f[MAXN];
bool vis[MAXN];

int gcd(int a, int b) {
    return b ? gcd(b, a % b) : a;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        vis[a[i]] = true;
    }
    for (int i = 1; i <= n; ++i) f[a[i]] = a[i];

    int ans = 0;
    for (int i = 1; i <= 1000000; ++i) {
        for (int j = 1; 1LL * i * j <= 1000000; ++j) {
            f[i] = gcd(f[i], f[i * j]);
        }
        if (f[i] == i && !vis[i]) ++ans;
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

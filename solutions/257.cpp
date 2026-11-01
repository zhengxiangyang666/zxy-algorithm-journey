#include <bits/stdc++.h>
using namespace std;


int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> p(n), s(n);
        for (int i = 0; i < n; ++i) cin >> p[i];
        for (int i = 0; i < n; ++i) cin >> s[i];
        bool ok = true;
        // 1. 前缀 gcd 非增且整除
        for (int i = 0; i < n - 1; ++i) {
            if (p[i] % p[i + 1] != 0) {
                ok = false;
                break;
            }
        }
        // 2. 后缀 gcd 非减且整除
        for (int i = 0; i < n - 1; ++i) {
            if (s[i + 1] % s[i] != 0) {
                ok = false;
                break;
            }
        }
        // 3. 首尾全局 gcd 相等
        if (p[n - 1] != s[0]) ok = false;
        // 4. 对每个 i，p[i] 和 s[i+1] 的 gcd 等于全局 gcd
        int G = p[n - 1];
        for (int i = 0; i < n - 1; ++i) {
            if (gcd(p[i], s[i + 1]) != G) {
                ok = false;
                break;
            }
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}

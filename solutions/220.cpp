#include <iostream>
using namespace std;

long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        long long n, m, a, b;
        cin >> n >> m >> a >> b;
        bool ok = (gcd(n, a) == 1) && (gcd(m, b) == 1) && (gcd(n, m) <= 2);
        cout << (ok ? "YES" : "NO") << "\n";
    }
    return 0;
}

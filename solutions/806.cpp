#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

bool isPrime(int n) {
    if (n < 4) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

void solve() {
    int x, d;
    cin >> x >> d;

    int k = 0;
    while (x % d == 0) {
        x /= d;
        ++k;
    }

    if (k < 2) {
        cout << "NO" << endl;
    } else if (!isPrime(x)) {
        cout << "YES" << endl;
    } else if (isPrime(d)) {
        cout << "NO" << endl;
    } else {
        if (k > (x * x == d) + 2) cout << "YES" << endl;
        else cout << "NO" << endl;
    }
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

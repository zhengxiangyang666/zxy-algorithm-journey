#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        long long p, q;
        cin >> p >> q;
        if (q == 1) {
            cout << "Alice\n";
            continue;
        }
        if (2 * q == 3 * p) {
            cout << "Bob\n";
        } else if (2 * q > 3 * p) {
            cout << "Alice\n";
        } else {
            cout << "Bob\n";
        }
    }
    return 0;
}

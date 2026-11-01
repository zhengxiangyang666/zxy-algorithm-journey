#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t;
    cin >> t;
    const long long P = 1LL << 48;   // 2^48
    
    while (t--) {
        long long x, y;
        cin >> x >> y;
        if (x == y) {
            cout << -1 << '\n';
        } else {
            cout << P - max(x, y) << '\n';
        }
    }
    return 0;
}

#include <iostream>
using namespace std;
using ll = long long;

int t;
ll n, k;

int main() {
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    for (cin >> t; t; --t) {
        cin >> n >> k;
        ll cnt = 1, tmp = n;
        while (k > (tmp + 1) >> 1) {
            k -= (tmp + 1) >> 1;
            tmp >>= 1;
            cnt <<= 1;
        }
        cout << (k * cnt << 1) - cnt << '\n';
    }
    return 0;
}

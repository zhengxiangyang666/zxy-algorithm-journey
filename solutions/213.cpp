#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, k;
        cin >> n >> m >> k;
        int l = 0, r = 0;
        for (int i = 1; i <= n; ++i) {
            if (l < k - 1 && l + r + max(l + 1, r) <= m) {
                ++l;
            }
            if (r < n - k && l + r + max(l, r + 1) <= m) {
                ++r;
            }
        }
        cout << l + r + 1 << '\n';
    }
    return 0;
}

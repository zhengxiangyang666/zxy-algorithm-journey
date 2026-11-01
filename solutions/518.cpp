#include <bits/stdc++.h>
using namespace std;
using i64=long long;
void solve() {
    int n;
    cin >> n;
    int k = 0, sum = 0;
    int x = n;
    for (int p = 2; p * p <= x; p++) {
        if (x % p == 0)
         {
            k++;
            int cnt = 0;
            while (x % p == 0) {
              x /= p;
                 cnt++;
            }
            sum += cnt;
        }
    }
    if (x > 1) {
        k++;
        sum++;
    }
    cout << k + sum - 1 <<endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, k;
        cin >> n >> m >> k;
        int mod;
        if (n < (m + 1) * k)
            mod = k;           // 情形一
        else
            mod = n / (m + 1); // 情形二，注意整数除法即 floor
        for (int i = 0; i < n; ++i) {
            cout << i % mod << " \n"[i == n - 1];
        }
    }
    return 0;
}

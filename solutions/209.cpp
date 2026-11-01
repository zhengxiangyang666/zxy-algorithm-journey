#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> p(n + 1);
    p[n] = 1;
    for (int i = 2; i <= n - 1; ++i) {//因为异或可能会大于n所以分类讨论
        p[i] = i ^ 1;
    }
    if (n % 2 == 0) p[1] = n;
    else p[1] = n - 1;
    for (int i = 1; i <= n; ++i) {
        cout << p[i] << " \n"[i == n];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

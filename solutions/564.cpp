#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n, k;
    cin >> n >> k;
    if (n == 1) {
        if (k == 1) {
            cout << "YES" << endl;
            cout << 0 << endl;
        } else {
            cout << "NO" << endl;
        }
        return;
    }
    int p = 0;
    int tmp = n - 1;
    while (tmp > 1) {
        tmp >>= 1;
        ++p;
    }
    int M = (1 << (p + 1)) - 1;
    int X = k ^ n;
    if (X > M) {
        cout << "NO" << endl;
        return;
    }
    vector<int> S;
    for (int b = 0; (1 << b) <= X; ++b) {
        if (X & (1 << b)) S.push_back(1 << b);
    }
    vector<bool> inS(n, false);
    for (int x : S) inS[x] = true;
    vector<int> ans;
    for (int i = 1; i < n; ++i)
        if (!inS[i]) ans.push_back(i);
    ans.push_back(0);
    for (int x : S) ans.push_back(x);

    cout << "YES" << endl;
    for (int i = 0; i < n; ++i) {
        cout << ans[i] << (i == n - 1 ? "" : " ");
    }
    cout << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<int> prefix(n);
    prefix[0] = a[0];
    for (int i = 1; i < n; ++i) prefix[i] = prefix[i - 1] + a[i];

    vector<int> sufix(n + 1, 0);
    int cur = 0;
    for (int i = n - 1; i >= 0; --i) {
        cur = max(0, cur + a[i]);
        sufix[i] = max(sufix[i + 1], cur);
    }

    int ans = 0;
    for (int i = 0; i < n; ++i) {
        ans = max(ans, prefix[i] + sufix[i + 1]);
    }
    ans = max(ans, prefix[n - 1]);

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

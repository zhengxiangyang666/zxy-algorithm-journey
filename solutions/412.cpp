#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> l(n), r(n), c(n);
    for (int i = 0; i < n; ++i) cin >> l[i] >> r[i] >> c[i];

    sort(l.begin(), l.end());
    sort(r.begin(), r.end());

    vector<int> diff(n);
    int p = 0;
    stack<int> st;
    for (int i = 0; i < n; ++i) {
        while (p < n && l[p] < r[i]) {
            st.push(l[p]);
            ++p;
        }
        diff[i] = r[i] - st.top();
        st.pop();
    }

    sort(diff.begin(), diff.end());
    sort(c.begin(), c.end());

    i64 ans = 0;
    for (int i = 0; i < n; ++i) {
        ans += 1LL * diff[i] * c[n - 1 - i];
    }
    cout << ans << '\n';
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

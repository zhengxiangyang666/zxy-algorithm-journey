#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 x;
    int k;
    cin >> x >> k;

    set<i64> st;
    i64 cur = x;
    int rem = k;

    while (true) {
        i64 val = cur;
        for (int t = 0; t <= rem; ++t) {
            st.insert(val);
            if (val > 1000000000LL) break;
            val = val * val;
        }
        if (cur == 1 || rem == 0) break;
        cur = (i64)sqrt((long double)cur);
        --rem;
    }

    cout << st.size() << endl;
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

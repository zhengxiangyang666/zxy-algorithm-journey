#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int q;
    cin >> q;
    multiset<int> L, R;

    while (q--) {
        char op;
        int l, r;
        cin >> op >> l >> r;

        if (op == '+') {
            L.insert(l);
            R.insert(r);
        } else {
            auto itL = L.find(l);
            if (itL != L.end()) L.erase(itL);
            auto itR = R.find(r);
            if (itR != R.end()) R.erase(itR);
        }

        if (!L.empty() && !R.empty() && *R.begin() < *L.rbegin()) {
            cout << "YES" << endl;
        } else {
            cout << "NO" << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

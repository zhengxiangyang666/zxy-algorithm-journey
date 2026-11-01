#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 x;
    int k;
    cin >> x >> k;

    vector<pair<i64, i64>> p;
    p.reserve(100005);

    for (int i = 0; i < k; ++i) {
        int l;
        cin >> l;
        i64 mi = (1LL << 60);
        i64 sum = 0;
        for (int j = 0; j < l; ++j) {
            i64 a;
            cin >> a;
            sum += a;
            if (sum > 0) {
                p.push_back({-mi, sum});
                sum = 0;
            } else {
                mi = min(mi, sum);
            }
        }
    }

    sort(p.begin(), p.end());

    for (auto &pr : p) {
        i64 need = -pr.first;
        if (x >= need) {
            x += pr.second;
        } else {
            break;
        }
    }

    cout << x << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

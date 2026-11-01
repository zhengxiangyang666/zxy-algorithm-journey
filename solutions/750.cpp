#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        unordered_map<ll, int> cnt_x, cnt_sum;
        for (int i = 0; i < n; ++i) {
            ll x, y;
            cin >> x >> y;
            cnt_x[x]++;
            cnt_sum[x + y]++;
        }
        ll x0 = -1, s0 = -1;
        for (auto &p : cnt_x) if (p.second & 1) { x0 = p.first; break; }
        for (auto &p : cnt_sum) if (p.second & 1) { s0 = p.first; break; }
        cout << x0 << ' ' << s0 - x0 << '\n';
    }
    return 0;
}

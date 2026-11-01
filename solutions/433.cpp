#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

struct City {
    i64 a, w;
    int rk;
};

bool cmp(const City& x, const City& y) {
    return x.w > y.w;
}

void solve() {
    int n, c;
    cin >> n >> c;
    vector<City> ct(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> ct[i].a;
        ct[i].w = ct[i].a - 1LL * i * c;
        ct[i].rk = i;
    }
    sort(ct.begin() + 2, ct.end(), cmp);

    i64 sum = ct[1].a;
    for (int i = 2; i <= n; ++i) {
        if (sum + ct[i].a >= 1LL * ct[i].rk * c) {
            sum += ct[i].a;
        } else {
            cout << "No" << endl;
            return;
        }
    }
    cout << "Yes" << endl;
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

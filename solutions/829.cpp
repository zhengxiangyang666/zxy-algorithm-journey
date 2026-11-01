#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

struct Rain {
    i64 x, p;
    int id;
    int ans;
};

void solve() {
    int n;
    i64 m;
    cin >> n >> m;

    vector<Rain> rains(n);
    vector<i64> xs;
    xs.reserve(n);

    for (int i = 0; i < n; ++i) {
        cin >> rains[i].x >> rains[i].p;
        rains[i].id = i;
        rains[i].ans = 0;
        xs.push_back(rains[i].x);
    }

    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int len = xs.size();

    vector<i64> b(len + 1, 0), c(len + 1, 0);

    for (auto &r : rains) {
        int pos = lower_bound(xs.begin(), xs.end(), r.x) - xs.begin();
        i64 left = r.x - r.p;
        i64 right = r.x + r.p;

        int L = lower_bound(xs.begin(), xs.end(), left) - xs.begin();
        int R = upper_bound(xs.begin(), xs.end(), right) - xs.begin() - 1;

        if (L <= pos) {
            b[L] += r.p - r.x;
            b[pos + 1] -= r.p - r.x;
            c[L] += 1;
            c[pos + 1] -= 1;
        }

        if (pos + 1 <= R) {
            b[pos + 1] += r.p + r.x;
            b[R + 1] -= r.p + r.x;
            c[pos + 1] -= 1;
            c[R + 1] += 1;
        }
    }

    vector<i64> A(len);
    i64 curB = 0, curC = 0;
    for (int i = 0; i < len; ++i) {
        curB += b[i];
        curC += c[i];
        A[i] = curB + curC * xs[i];
    }

    i64 mx1 = -(1LL << 60), mx2 = -(1LL << 60);
    for (int i = 0; i < len; ++i) {
        if (A[i] > m) {
            mx1 = max(mx1, A[i] - xs[i]);
            mx2 = max(mx2, A[i] + xs[i]);
        }
    }

    for (auto &r : rains) {
        if (r.p - r.x + m >= mx1 && r.p + r.x + m >= mx2) {
            r.ans = 1;
        } else {
            r.ans = 0;
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << rains[i].ans;
    }
    cout << endl;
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

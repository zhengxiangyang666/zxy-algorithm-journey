#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int query_and(int i, int j) {
    cout << "and " << i << " " << j << endl;
    int res;
    cin >> res;
    return res;
}

int query_or(int i, int j) {
    cout << "or " << i << " " << j << endl;
    int res;
    cin >> res;
    return res;
}

void solve() {
    int n, k;
    cin >> n >> k;

    vector<i64> sum1(n + 1, 0);

    for (int i = 2; i <= n; ++i) {
        int and_val = query_and(1, i);
        int or_val = query_or(1, i);
        sum1[i] = and_val + or_val;
    }

    int and23 = query_and(2, 3);
    int or23 = query_or(2, 3);
    i64 s23 = and23 + or23;

    i64 s12 = sum1[2];
    i64 s13 = sum1[3];
    i64 a1 = (s12 + s13 - s23) / 2;
    i64 a2 = (s12 + s23 - s13) / 2;
    i64 a3 = (s13 + s23 - s12) / 2;

    vector<i64> a(n + 1);
    a[1] = a1;
    a[2] = a2;
    a[3] = a3;

    for (int i = 4; i <= n; ++i) {
        a[i] = sum1[i] - a1;
    }

    sort(a.begin() + 1, a.end());
    cout << "finish " << a[k] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

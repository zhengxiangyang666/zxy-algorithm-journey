#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int n, c, d;
vector<int> a;
vector<i64> sufix;

bool check(int mid) {
    i64 times = d / (mid + 1);
    i64 r = d % (mid + 1);
    int take1 = min(n, mid + 1);
    int take2 = min(n, (int)r);
    i64 sum = sufix[n - take1] * times + sufix[n - take2];
    return sum >= c;
}

void solve() {
    cin >> n >> c >> d;
    a.resize(n);
    sufix.resize(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());
    sufix[n - 1] = a[n - 1];
    for (int i = n - 2; i >= 0; i--) sufix[i] = sufix[i + 1] + a[i];

    i64 mx = 1LL * a[n - 1] * d;
    if (mx < c) {
        cout << "Impossible" << endl;
        return;
    }

    int can_take = min(n, d);
    if (sufix[n - can_take] >= c) {
        cout << "Infinity" << endl;
        return;
    }

    int l = 0, r = d - 1, ans = -1;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

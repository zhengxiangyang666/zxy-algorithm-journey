#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
int n;
i64 k;
i64 a[MAXN], b[MAXN];
i64 Sum;
i64 check(i64 h) {
    i64 sum = 0;
    i64 t = h + k;
    for (int i = 1; i <= n; i++) {
        if (a[i] < h) {
            b[i] = h;
        } else if (a[i] > t) {
            b[i] = t;
        } else {
            b[i] = a[i];
        }
        sum += b[i];
    }
    return sum;
}

void solve() {
    cin >> n >> k;
    k++;

    Sum = 0;
    i64 mn = 1e18, mx = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        Sum += a[i];
        mn = min(mn, a[i]);
        mx = max(mx, a[i]);
    }

    i64 left = mn, right = mx - k;
    i64 ans = mn;
    while (left <=right) {
        i64 mid = (left + right ) / 2;
        if (check(mid) <= Sum) {
            ans = mid;
            left = mid;
        } else {
            right = mid - 1;
        }
    }
    i64 h = ans;
    i64 t = h + k;

    i64 sum = check(h);

    for (int i = 1; i <= n && sum < Sum; i++) {
        if (a[i] <= h) {
            b[i]++;
            sum++;
        }
    }

    for (int i = 1; i <= n && sum < Sum; i++) {
        if (a[i] > t) {
            b[i]++;
            sum++;
        }
    }

    i64 total = 0;
    k--;
    for (int i = 1; i <= n; i++) {
        if (b[i] < a[i]) {
            total += (a[i] - b[i]) * k;
        }
        total += b[i] * (b[i] + 1) / 2;
    }

    cout << total << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

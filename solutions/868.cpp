#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
int t, n;
i64 a[MAXN], pre[MAXN];
i64 work() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        pre[i] = pre[i - 1] + a[i];
    }
    i64 ans = (i64)4e18;
    for (int i = 1; i < n; ++i) {
        int cnt = n - i;
        i64 cur = 2 * pre[i - 1] + (cnt + 1) * a[i] + cnt * a[i + 1];
        ans = min(ans, cur);
    }
    ans = min(ans, n * a[1] + (n - 1) * a[n]);
    for (int i = 2; i < n; ++i) {
        int cnt = i - 2;
        i64 go = pre[n] - pre[i] + a[1];
        i64 cur = 2 * go + (cnt + 1) * a[i] + cnt * a[i + 1];
        ans = min(ans, cur);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> t;
    while (t--) {
        cout << work() << endl;
    }
    return 0;
}


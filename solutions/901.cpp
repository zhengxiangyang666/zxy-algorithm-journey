#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 500005;
const i64 INF = (i64)1e18;

int n;
i64 arr[MAXN];
i64 val[MAXN];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> arr[i];

    if (n % 2 == 1) {
        val[1] = arr[1];
        for (int i = 2; i <= n; ++i) {
            val[1] += arr[i] * (i % 2 ? -1 : 1);
        }
        val[1] /= 2;
        for (int i = 2; i <= n; ++i) {
            val[i] = arr[i] - val[i - 1];
        }

        i64 maxVal = 0, sumVal = 0;
        for (int i = 1; i <= n; ++i) {
            maxVal = max(maxVal, val[i]);
            sumVal += val[i];
        }
        cout << max(maxVal, (sumVal + n - 2) / (n - 1)) << endl;
    } else {
        i64 diff = 0;
        i64 minEven = INF, maxEven = 0;
        i64 minOdd = 0, maxOdd = 0;

        for (int i = 2; i <= n; ++i) {
            diff = -diff + arr[i];
            if (i % 2 == 0) {
                minEven = min(minEven, diff);
                maxEven = max(maxEven, diff);
            } else {
                minOdd = min(minOdd, diff);
                maxOdd = max(maxOdd, diff);
            }
        }

        i64 constVal = 0;
        for (int i = 2; i <= n; i += 2) constVal += arr[i];
        constVal = (constVal + n - 2) / (n - 1);

        i64 limitUp = minEven;
        i64 limitDown = -minOdd;
        i64 optimalL = (maxEven - maxOdd) / 2;
        i64 optimalR = (maxEven - maxOdd + 1) / 2;

        if (limitUp <= optimalL) {
            cout << max(maxEven - limitUp, constVal) << endl;
        } else if (limitDown >= optimalR) {
            cout << max(maxOdd + limitDown, constVal) << endl;
        } else {
            cout << max(maxEven - optimalL, constVal) << endl;
        }
    }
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

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int N = 3005;
int n, id[N], up[N], dn[N];
i64 a[N], b[N], c[N];

bool cmp(int x, int y) { return c[x] < c[y]; }

bool ok(int x, int y) {
    if (a[x] == a[y]) return b[x] == b[y] && c[x] != c[y];
    if (a[x] <= a[y]) return false;
    i64 db = b[x] - b[y], da = a[x] - a[y], dc = c[x] - c[y];
    return (__int128)db * db - (__int128)4 * da * dc < 0;
}

void solve() {
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i] >> c[i];
        id[i] = i;
        up[i] = 1;
        dn[i] = 1;
    }
    sort(id, id + n, cmp);
    for (int x = 0; x < n; ++x) {
        int i = id[x];
        for (int y = 0; y < x; ++y) {
            int j = id[y];
            if (ok(i, j)) up[i] = max(up[i], up[j] + 1);
        }
    }
    for (int x = n - 1; x >= 0; --x) {
        int i = id[x];
        for (int y = x + 1; y < n; ++y) {
            int j = id[y];
            if (ok(j, i)) dn[i] = max(dn[i], dn[j] + 1);
        }
    }
    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << up[i] + dn[i] - 1;
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

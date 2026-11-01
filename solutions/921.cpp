#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
using i128 = __int128;

const double INF = 1e30;

i64 w, x1, x2, yc, u, v;

double cal(i64 x) {
    i128 a = (i128)v * v - (i128)u * u;
    i128 b = -2 * (i128)x * u;
    i128 c = -((i128)x * x + (i128)yc * yc);

    if (a == 0) {
        if (b >= 0) return INF;
        return -(double)c / (double)b;
    }

    i128 delta = b * b - 4 * a * c;
    if (delta < 0) return INF;

    double sq = sqrt((double)delta);
    double da = (double)a, db = (double)b;
    double t1 = (-db + sq) / (2.0 * da);
    double t2 = (-db - sq) / (2.0 * da);

    double ans = INF;
    if (t1 >= 0) ans = min(ans, t1);
    if (t2 >= 0) ans = min(ans, t2);
    return ans;
}

void solve() {
    cin >> w >> x1 >> x2 >> yc >> u >> v;
    cout << fixed << setprecision(15);

    if ((x1 <= 0 && x2 <= 0 && u <= 0) || (x1 >= 0 && x2 >= 0 && u >= 0)) {
        cout << (double)w / v << endl;
        return;
    }

    double tMid = (double)yc / v;
    double L = x1 + u * tMid;
    double R = x2 + u * tMid;
    if (L >= 0 || R <= 0) {
        cout << (double)w / v << endl;
        return;
    }

    double base = min(cal(x1), cal(x2));
    cout << base + (double)(w - yc) / v << endl;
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

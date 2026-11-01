#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 1e5 + 5;
i64 pu[N], pv[N], qu[N], qv[N];

i64 gcd(i64 a, i64 b) {
    while (b) {
        i64 t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int dep(i64 A, i64 X) {
    if (X < 0 || X > A) return -1;
    if (X == 0) return 0;
    i64 g = gcd(X, A);
    X /= g; A /= g;
    int k = 0;
    while (A % 2 == 0) { A >>= 1; k++; }
    if (A != 1) return -1;
    return k;
}

void solve() {
    i64 A, B, X, Y;
    cin >> A >> B >> X >> Y;
    if (dep(A, X) < 0 || dep(B, Y) < 0) { cout << -1 << '\n'; return; }
    set<pair<i64, i64>> corner;
    corner.insert({0, 0});
    corner.insert({0, B});
    corner.insert({A, 0});
    corner.insert({A, B});
    int k = 0;
    i64 cx = X, cy = Y;
    while (!corner.count({cx, cy})) {
        i64 ax = (2 * cx <= A) ? 0 : A;
        i64 ay = (2 * cy <= B) ? 0 : B;
        i64 nx = 2 * cx - ax, ny = 2 * cy - ay;
        k++;
        pu[k] = nx; pv[k] = ny; qu[k] = ax; qv[k] = ay;
        cx = nx; cy = ny;
    }
    cout << k << '\n';
    for (int i = k; i >= 1; i--)
        cout << pu[i] << ' ' << pv[i] << ' ' << qu[i] << ' ' << qv[i] << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

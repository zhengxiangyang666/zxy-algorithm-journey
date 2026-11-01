#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
struct Point {
    i64 x, y;
    Point(i64 x = 0, i64 y = 0) : x(x), y(y) {}
    i64 operator^(const Point& other) const {
        return x * other.y - y * other.x;
    }
    i64 operator*(const Point& other) const {
        return x * other.x + y * other.y;
    }
    bool operator<(const Point& other) const {
        bool ha = (y > 0 || (y == 0 && x > 0));
        bool hb = (other.y > 0 || (other.y == 0 && other.x > 0));
        if (ha != hb) return ha > hb;
        return (*this ^ other) > 0;
    }
};
void solve() {
    int n;
    cin >> n;
    vector<Point> p;
    for (int i = 0; i < n; ++i) {
        i64 a, b, c;
        cin >> a >> b >> c;
        if (a == 0 && b == 0) continue;
        p.push_back(Point(a, b));
    }
    n = p.size();
    if (n == 0) {
        cout << 0 << "\n";
        return;
    }
    sort(p.begin(), p.end());
    vector<Point> q(2 * n);
    for (int i = 0; i < n; ++i) {
        q[i] = p[i];
        q[i + n] = p[i];
    }

    int ans = 0, r = 0;
    for (int l = 0; l < n; ++l) {
        if (r < l) r = l;
        while (r + 1 < l + n) {
            i64 cr = q[l] ^ q[r + 1];
            i64 dt = q[l] * q[r + 1];
            if (cr > 0 || (cr == 0 && dt > 0)) {
                ++r;
            } else {
                break;
            }
        }
        ans = max(ans, r - l + 1);
    }
    cout << ans << "\n";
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

#include <bits/stdc++.h>
using namespace std;
using ld = long double;

ld x, y, vx, vy;
ld Y1, Y2, vy1, vy2;
ld x1, x2, vx1, vx2;

void solve() {
    cin >> x >> y >> vx >> vy >> Y1 >> Y2 >> vy1 >> vy2 >> x1 >> x2 >> vx1 >> vx2;

    bool right = vx > 0;
    vx = fabs(vx);

    ld t = (Y2 - Y1) / (vy1 + vy2);
    ld ansx = x, ansy = Y1 + vy1 * t;

    ld base;
    if (right) base = vx > vx2 ? (x2 - x) / (vx - vx2) : 1e100L;
    else base = vx > vx1 ? (x - x1) / (vx - vx1) : 1e100L;

    if (base >= t) {
        ansx = x + (right ? vx : -vx) * t;
        cout << setprecision(15) << ansx << ' ' << ansy << '\n';
        return;
    }

    right = !right;
    ld now = t - base;

    if (vx1 == 0 && vx2 == 0) {
        ld d = (x2 - x1) / vx;
        int cnt = (int)(now / d);
        ld left = now - cnt * d;
        ld start = right ? x1 : x2;
        if (cnt & 1) {
            start = x1 + x2 - start;
            right = !right;
        }
        ansx = start + (right ? vx : -vx) * left;
        cout << setprecision(15) << ansx << ' ' << ansy << '\n';
        return;
    }

    ansx = right ? x1 - vx1 * base : x2 + vx2 * base;
    ld last = x2 - x1 + (vx1 + vx2) * base;

    while (now > 0) {
        ld dt;
        if (right) {
            if (vx <= vx2) {
                ansx += vx * now;
                break;
            }
            dt = last / (vx - vx2);
        } else {
            if (vx <= vx1) {
                ansx -= vx * now;
                break;
            }
            dt = last / (vx - vx1);
        }

        if (dt >= now) {
            ansx += (right ? vx : -vx) * now;
            break;
        }

        now -= dt;
        ansx += (right ? vx : -vx) * dt;
        last += (vx1 + vx2) * dt;
        right = !right;
    }

    cout << setprecision(15) << ansx << ' ' << ansy << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

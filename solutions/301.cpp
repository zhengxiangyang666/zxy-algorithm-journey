#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 get_number(i64 x, i64 y, int m) {
    if (m == 0) return 1;
    i64 t = 1LL << (m - 1);
    if (x <= t && y <= t) {
        return get_number(x, y, m - 1);
    } else if (x > t && y > t) {
        return get_number(x - t, y - t, m - 1) + t * t;
    } else if (x > t && y <= t) {
        return get_number(x - t, y, m - 1) + 2 * t * t;
    } else {
        return get_number(x, y - t, m - 1) + 3 * t * t;
    }
}

pair<i64, i64> get_coord(i64 d, int m) {
    if (m == 0) return {1, 1};
    i64 t = 1LL << (m - 1);
    i64 block = t * t;
    if (d <= block) {  //左上
        return get_coord(d, m - 1);
    } else if (d <= 2 * block) {//右下
        auto [x, y] = get_coord(d - block, m - 1);
        return {x + t, y + t};
    } else if (d <= 3 * block) {//左下
        auto [x, y] = get_coord(d - 2 * block, m - 1);
        return {x + t, y};
    } else {//右上
        auto [x, y] = get_coord(d - 3 * block, m - 1);
        return {x, y + t};
    }
}

void solve() {
    int n, q;
    cin >> n >> q;
    while (q--) {
        string type;
        cin >> type;
        if (type == "->") {
            i64 x, y;
            cin >> x >> y;
            cout << get_number(x, y, n) << '\n';
        } else {
            i64 d;
            cin >> d;
            auto [x, y] = get_coord(d, n);
            cout << x << ' ' << y << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

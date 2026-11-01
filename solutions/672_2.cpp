#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    string s;
    cin >> n >> m;
    cin >> s;

    int h = 0, l = 0;          // 列偏移、行偏移
    int min_h = 0, max_h = 0;
    int min_l = 0, max_l = 0;
    int r = 1, c = 1;

    for (char ch : s) {
        if (ch == 'L') --h;
        else if (ch == 'R') ++h;
        else if (ch == 'U') --l;
        else if (ch == 'D') ++l;

        min_h = min(min_h, h);
        max_h = max(max_h, h);
        min_l = min(min_l, l);
        max_l = max(max_l, l);

        int row_low = 1 - min_l;
        int row_high = n - max_l;
        int col_low = 1 - min_h;
        int col_high = m - max_h;

        if (row_low <= row_high && col_low <= col_high) {
            r = row_low;
            c = col_low;
        } else {
            break;
        }
    }

    cout << r << ' ' << c << endl;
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

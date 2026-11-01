#include <bits/stdc++.h>
using namespace std;

void solve() {
    int h, w, xa, ya, xb, yb;
    cin >> h >> w >> xa >> ya >> xb >> yb;

    if (xa >= xb) {
        cout << "Draw\n";
        return;
    }

    int d = xb - xa;

    if (d % 2 == 0) {
        if (ya == yb) {
            cout << "Bob\n";
            return;
        }
        int n_turns;
        if (ya < yb) n_turns = yb - 1;
        else n_turns = w - yb;

        if (xb - 2 * n_turns >= xa) cout << "Bob\n";
        else cout << "Draw\n";
    } else {
        xa++;
        if (yb > ya) ya++;
        else if (yb < ya) ya--;

        if (ya == yb) {
            cout << "Alice\n";
            return;
        }
        int n_turns;
        if (ya < yb) n_turns = w - ya;
        else n_turns = ya - 1;

        if (xb - 2 * n_turns >= xa) cout << "Alice\n";
        else cout << "Draw\n";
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

#include <bits/stdc++.h>
using namespace std;

int ask(int x, int y) {
    cout << "? " << x << " " << y << endl;
    int res;
    cin >> res;
    return res;
}

void solve() {
    int n;
    cin >> n;
    vector<int> p(n + 5, 0);
    p[1] = 0;
    int t = 0;
    for (int i = 2; i <= n - 1; ++i) {
        int r = ask(1, i);
        if (r == 0) {
            t = i;
            break;
        } else {
            p[i] = 0;
        }
    }
    p[t] = 1;
    int now = 2;
    for (int i = t + 1; i <= n - 1; ++i) {
        while (ask(now, i) == 1) ++now;
        p[i] = now;
        ++now;
    }
    cout << "! ";
    for (int i = 1; i <= n - 1; ++i) cout << p[i] << " ";
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

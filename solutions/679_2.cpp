#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 ask(int a, int b) {
    cout << "? " << a << " " << b << endl;
    i64 x;
    cin >> x;
    return x;
}

void solve() {
    for (int i = 2; i <= 26; ++i) {
        i64 x = ask(1, i);
        i64 y = ask(i, 1);
        if (x == -1) {
            cout << "! " << i - 1 << endl;
            return;
        }
        if (x != y) {
            cout << "! " << x + y << endl;
            return;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) cin >> p[i];

    int a = 0, b = 0, c = 0;
    for (int i = 1; i <= n; ++i) {
        if (p[i] == i) a++;
        if (p[i] == n - i + 1) b++;
        if (p[i] != i && p[i] != n - i + 1) c++;
    }

    if (a >= b + c) cout << "First" << endl;
    else if (b > a + c) cout << "Second" << endl;
    else cout << "Tie" << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();

    return 0;
}

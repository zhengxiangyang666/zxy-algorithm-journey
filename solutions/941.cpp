#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using i64 = long long;

const i64 L = 720720;   // lcm(1..16)

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            i64 a;
            cin >> a;
            cout << (((i + j) & 1) ? L + a * a * a * a : L) << ' ';
        }
        cout << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

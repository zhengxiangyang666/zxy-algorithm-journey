#include <bits/stdc++.h>
using namespace std;
void solve() {
    int t, k;
    long long x = 0;
    string s;
    cin >> t;
    if (t == 1) cin >> k >> x;
    cin >> s;
    int p = 0;
    for (int i = 0; i < (int)s.size(); i++)
        if (s[i] == '1') p ^= i;
    if (t == 1) cout << (p ^ (int)(x - 1)) + 1 << "\n";
    else cout << p + 1 << "\n";
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

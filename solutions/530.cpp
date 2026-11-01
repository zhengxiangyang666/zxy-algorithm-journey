#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
int p[N];

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        p[x] = i;
    }
    int k = n >> 1;
    while (k && p[k] < p[k + 1] && p[n - k + 1] > p[n - k]) --k;
    cout << k << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

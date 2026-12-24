#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;

int n, m;
double f[MAXN];
vector<int> divs[MAXN];

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        for (int j = i; j <= n; j += i) {
            divs[j].push_back(i);
        }
    }

    for (int i = 1; i <= n; ++i) {
        f[i] = i;
    }

    for (int t = 100; t--; ) {
        for (int i = 1; i <= n; ++i) {
            double s = 0;
            int c = 0;
            for (int d : divs[i]) {
                s += f[d - 1];
                ++c;
            }
            for (int j = i + i; j <= n; j += i) {
                s += f[j - 1];
                ++c;
            }
            f[i] = 1 + min(f[i - 1], s / c);
        }
    }

    cout << fixed << setprecision(10);
    while (m--) {
        int x;
        cin >> x;
        cout << f[x] << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

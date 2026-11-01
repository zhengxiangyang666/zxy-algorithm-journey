#include <bits/stdc++.h>
using namespace std;

const int MAXN = 3e5 + 5;
int n, a[MAXN];
vector<int> ed[MAXN];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        ed[i].clear();
    }
    for (int i = 1; i <= n; ++i) {
        ed[a[i]].push_back(i); 
            }

    int ans = 0;
    for (int i = 1; i <= n - 1; ++i) {
        int j = (int)ed[i].size() - 1;   // 左部最右端
        while (j >= 0 && !ed[i + 1].empty()) {
            if (ed[i][j] < ed[i + 1].back()) {
                ed[i + 1].pop_back();
                ans++;
            }
            j--;
        }
    }
    cout << ans << '\n';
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

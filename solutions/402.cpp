#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m, k;
    cin >> n >> k >> m;
    string s;
    cin >> s;

    int type = 0;
    int cnt = 0;
    int vis[26] = {};
    char end = 'a' + k;
    vector<char> last;

    for (int i = 0; i < m; i++) {
        int id = s[i] - 'a';
        if (id >= k) continue;
        if (vis[id] == 0) type++;
        vis[id]++;
        if (type == k) {
            cnt++;
            last.push_back(s[i]);
            type = 0;
            for (int j = 0; j < 26; j++) vis[j] = 0;
        }
    }

    if (cnt >= n) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;

        string ans;
        for (int i = 0; i < cnt; i++) ans.push_back(last[i]);

        char target = 'a';
        for (int i = 0; i < k; i++) {
            if (vis[i] == 0) {
                target = char('a' + i);
                break;
            }
        }
        while ((int)ans.size() < n) ans.push_back(target);

        cout << ans << endl;
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

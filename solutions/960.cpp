#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    string s;
    cin >> s;
    int n = s.size();
    if (s[0] != '>' || s.substr(n - 3) != ">>>" || s.find('-') == string::npos) {
        cout << "No\n";
        return;
    }
    vector<pair<int, int>> ops;
    for (int i = 0; i < n; ) {
        if (s[i] == '-') {
            int j = i;
            while (j < n && s[j] == '-') j++;
            ops.push_back({i, j - i + 4});
            i = j;
        } else i++;
    }
    cout << "Yes\n" << ops.size() << '\n';
    for (auto &op : ops) cout << op.first << ' ' << op.second << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

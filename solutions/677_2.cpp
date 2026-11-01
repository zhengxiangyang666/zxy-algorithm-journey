#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int ask(int a, int b) {
    cout << "? " << a << " " << b << endl;
    int x;
    cin >> x;
    return x;
}

void solve() {
    int m;
    cin >> m;
    int n = (1 << m);
    vector<int> player;
    for (int i = 1; i <= n; ++i) player.push_back(i);

    while (true) {
        vector<int> tmp;
        for (int i = 0; i + 3 < (int)player.size(); i += 4) {
            int a = player[i], b = player[i + 1], c = player[i + 2], d = player[i + 3];
            int x = ask(a, c);
            int ans;
            if (x == 0) {
                int y = ask(b, d);
                ans = (y == 1 ? b : d);
            } else if (x == 1) {
                int y = ask(a, d);
                ans = (y == 1 ? a : d);
            } else {
                int y = ask(c, b);
                ans = (y == 1 ? c : b);
            }
            tmp.push_back(ans);
        }

        if (n != 2) player.swap(tmp);

        if (player.size() == 1) break;

        if (player.size() == 2) {
            int x = ask(player[0], player[1]);
            player = (x == 1 ? vector<int>{player[0]} : vector<int>{player[1]});
            break;
        }
    }

    cout << "! " << player[0] << endl;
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

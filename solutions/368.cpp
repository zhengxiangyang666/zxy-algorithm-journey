#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    string s;
    cin >> n >> s;

    int dx = 0, dy = 0;
    for (char c : s) {
        if (c == 'E') dx++;
        else if (c == 'W') dx--;
        else if (c == 'N') dy++;
        else if (c == 'S') dy--;
    }

    if (dx % 2 != 0 || dy % 2 != 0 || n == 1) {
        cout << "NO\n";
        return;
    }

    string ans(n, 'R');

    if (dx == 0 && dy == 0) {
        // 找一对相反指令
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if ((s[i] == 'N' && s[j] == 'S') ||
                    (s[i] == 'S' && s[j] == 'N') ||
                    (s[i] == 'E' && s[j] == 'W') ||
                    (s[i] == 'W' && s[j] == 'E')) {
                    ans[i] = ans[j] = 'H';
                    cout << ans << '\n';
                    return;
                }
            }
        }
        // 理论上不会执行到这里，因为总位移为0必有相反指令
        cout << "NO\n";
        return;
    }

    // 直升机需要一半位移
    int need_x = dx / 2;
    int need_y = dy / 2;

    for (int i = 0; i < n; ++i) {
        char c = s[i];
        if (c == 'E' && need_x > 0) {
            ans[i] = 'H';
            need_x--;
        } else if (c == 'W' && need_x < 0) {
            ans[i] = 'H';
            need_x++;
        } else if (c == 'N' && need_y > 0) {
            ans[i] = 'H';
            need_y--;
        } else if (c == 'S' && need_y < 0) {
            ans[i] = 'H';
            need_y++;
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int pos[200005];
int n, m;

void solve() {
    cin >> n >> m;
    int End = n + m + 1;
    vector<vector<int>> val(End, vector<int>(2));
    for (int i = 0; i < End; i++) cin >> val[i][0];
    for (int i = 0; i < End; i++) cin >> val[i][1];

    int cnt1 = 0, cnt2 = 0;
    i64 ans = 0;
    int pos1 = -1, pos2 = -1;
    bool flag1 = false, flag2 = false;
    int last0 = -1, last1 = -1;

    for (int i = 0; i < n + m; i++) {
        if (val[i][0] > val[i][1]) {
            if (cnt1 < n) {
                ans += val[i][0];
                cnt1++;
                pos[i] = 0;
                last0 = i;
            } else {
                if (!flag1) {
                    pos1 = i;
                    flag1 = true;
                }
                ans += val[i][1];
                cnt2++;
                pos[i] = 1;
                last1 = i;
            }
        } else {
            if (cnt2 < m) {
                ans += val[i][1];
                cnt2++;
                pos[i] = 1;
                last1 = i;
            } else {
                if (!flag2) {
                    pos2 = i;
                    flag2 = true;
                }
                ans += val[i][0];
                cnt1++;
                pos[i] = 0;
                last0 = i;
            }
        }
    }

    vector<int> anss(End);
    anss[End - 1] = ans;
    int lastIdx = End - 1;

    for (int i = 0; i < End - 1; i++) {
        int cur = ans;
        cur -= val[i][pos[i]];

        if (pos[i] == 0) {
            if (flag1 && i <= last0) {
                cur -= val[pos1][1];
                cur += val[pos1][0];
                cur += val[lastIdx][1];
            } else {
                cur += val[lastIdx][0];
            }
        } else {
            if (flag2 && i <= last1) {
                cur -= val[pos2][0];
                cur += val[pos2][1];
                cur += val[lastIdx][0];
            } else {
                cur += val[lastIdx][1];
            }
        }
        anss[i] = cur;
    }

    for (int i = 0; i < End; i++) {
        cout << anss[i] << (i == End - 1 ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

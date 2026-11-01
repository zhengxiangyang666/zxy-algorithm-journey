#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s;
    cin >> s;
    int cnt = 0;  //当前有多少个数字
    int pos1 = 0;  //前多少个有序的下表
    int now = 1;    //当前是有序还是无序
    int pos0 = 0;   //无序开始的位置
    bool flag = true;

    for (char c : s) {
        if (c == '+') {
            cnt++;
        }
        else if (c == '-') {
            cnt--;
            if (now == 0 && cnt == pos0 - 1) {
                now = 1;
                pos0 = 0;
            }
            pos1 = min(pos1, cnt);
        }
        else if (c == '0') {
            if (now == 0) continue;
            if (cnt <= 1) {
                flag = false;
                break;
            }
            if (pos1 >= cnt) {
                flag = false;
                break;
            }
            pos0 = cnt;
            now = 0;
        }
        else {
            if (now == 0) {
                flag = false;
                break;
            }
            pos1 = cnt;
        }
    }
    cout << (flag ? "Yes" : "No") << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

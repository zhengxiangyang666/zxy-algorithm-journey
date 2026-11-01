#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int n, a[N], seg[N], segCnt;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    int cur = -1;
    for (int i = 1; i <= n; i++) {
        if (cur == -1) {
            cur = a[i];
            continue;
        }
        if (a[i] == 0) {
            seg[++segCnt] = cur;
            cur = 0;
            continue;
        }
        if (cur == 0) {
            seg[++segCnt] = cur;
            cur = a[i];
            continue;
        }
        if (cur == 1 && a[i] == 2) {
            cur = 2;
        }
    }
    if (cur != -1) seg[++segCnt] = cur;
    int state = 0, ans = 0;
    for (int i = 1; i <= segCnt; i++) {
        if (seg[i] == 0) {
            if (state == 1) {
                ans++;
            } else if (state == -1) {
                state = 0;
            } else {
                state = 1;
            }
        } else if (seg[i] == 1) {
            ans++;
            if (state == 1) state = 0;
            else state = -1;
        } else {
            ans++;
            state = -1;
        }
    }
    if (state == 1) ans++;
    cout << ans << '\n';
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
void solve() {
    int n;
    i64 x, y;
    string s;
    cin >> n >> x >> y >> s;
    vector<i64> p(n);
    int cnt0 = 0, cnt1 = 0;
    i64 sumx = x, sumy = y;
    for (int i = 0; i < n; ++i) {
        cin >> p[i];
        if (s[i] == '1') {
            i64 cy = p[i] / 2 + 1;
            i64 cx = p[i] - cy;
            sumx -= cx;
            sumy -= cy;
            cnt1++;
        }
        else {
            i64 cx = p[i] / 2 + 1;
            i64 cy = p[i] - cx;
            sumx -= cx;
            sumy -= cy;
            cnt0++;
        }
    }
    if (sumx < 0 && sumy < 0) {
        cout << "NO" << endl;
        return;
    }
    if (sumx >= 0 && sumy >= 0) {
        if (cnt0 && cnt1) {
            cout << "YES" << endl;
            return;
        }
        if (cnt1) {
            i64 tmpX = sumx;
            for (int i = 0; i < n; ++i) {
                if (s[i] == '1') {
                    i64 cy = p[i] / 2 + 1;
                    i64 cx = p[i] - cy;
                    tmpX -= max(0LL, cy - cx - 1);
                }
            }
            if (sumy >= tmpX) {
                cout << "YES" << endl;
                return;
            }
        }
        if (cnt0) {
            i64 tmpY = sumy;
            for (int i = 0; i < n; ++i) {
                if (s[i] == '0') {
                    i64 cx = p[i] / 2 + 1;
                    i64 cy = p[i] - cx;
                    tmpY -= max(0LL, cx - cy - 1);
                }
            }
            if (sumx >= tmpY) {
                cout << "YES" << endl;
                return;
            }
        }
        cout << "NO" << endl;
        return;
    }
    if (sumx < 0 && sumy >= 0) {
        if (-sumx > sumy) {
            cout << "NO" << endl;
            return;
        }
        for (int i = 0; i < n; ++i) {
            if (s[i] == '1') {
                i64 cy = p[i] / 2 + 1;
                i64 cx = p[i] - cy;
                i64 can = min({ cx, sumy, -sumx });
                sumx += can;
                sumy -= can;
                if (sumx >= 0) {
                    cout << "YES" << endl;
                    return;
                }
            }
        }
        cout << "NO" << endl;
        return;
    }
    if (sumy < 0 && sumx >= 0) {
        if (-sumy > sumx) {
            cout << "NO" << endl;
            return;
        }
        for (int i = 0; i < n; ++i) {
            if (s[i] == '0') {
                i64 cx = p[i] / 2 + 1;
                i64 cy = p[i] - cx;
                i64 can = min({ cy, sumx, -sumy });
                sumy += can;
                sumx -= can;
                if (sumy >= 0) {
                    cout << "YES" << endl;
                    return;
                }
            }
        }
        cout << "NO" << endl;
        return;
    }
    cout << "NO" << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

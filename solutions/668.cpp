#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 205;
int a[MAXN], sum[10], cnt[10];

void askZero() {
    cout << "- 0" << endl;
}

void askRemove(int n, int k, int m) {
    cout << "-";
    cout << ' ' << m;
    for (int i = 1; i <= n; ++i) {
        if (a[i] != k) cout << ' ' << i;
    }
    cout << endl;
}

void askAns(int idx) {
    cout << "! " << idx << endl;
}

void clearArr(int arr[], int len) {
    for (int i = 0; i < len; ++i) arr[i] = 0;
}

void solve() {
    int n, k;
    cin >> n;
    clearArr(sum, 10);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        sum[a[i]]++;
    }
    askZero();
    while (true) {
        clearArr(cnt, 10);
        for (int i = 1; i <= n; ++i) {
            cin >> a[i];
            cnt[a[i]]++;
        }
        for (k = 1; k <= 9; ++k) {
            if (cnt[k] == sum[k] + 1) break;
        }
        if (k != 10) break;
        askZero();
    }
    int m = 0;
    for (int i = 1; i <= n; ++i) {
        if (a[i] != k) m++;
    }
    askRemove(n, k, m);
    n -= m;
    while (true) {
        for (int i = 1; i <= n; ++i) cin >> a[i];
        for (int i = 1; i <= n; ++i) {
            if (a[i] != k) {
                askAns(i);
                return;
            }
        }
        askZero();
    }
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

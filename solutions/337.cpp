#include<iostream>
#include<vector>
#include<cstring>
using namespace std;
int t, n;
int a[606];

int query(int x, vector<int>& asks) {
    cout << "? " << asks.size() + 1 << " " << x;
    for (int idx : asks) cout << " " << idx;
    cout << endl;
    int res;
    cin >> res;
    return res;
}

void solve() {
    cin >> n;
    memset(a, 0, sizeof(a));
    vector<int> asks;
    asks.push_back(1);
    for (int i = 2; i <= 2 * n; i++) {
        int res = query(i, asks);
        if (res) {
            a[i] = res;
        } else {
            asks.push_back(i);
        }
    }
    vector<int> tmp;
    for (int i = 1; i <= 2 * n; i++) {
        if (a[i]) tmp.push_back(i);
    }
    for (int i = 1; i <= 2 * n; i++) {
        if (a[i]) continue;
        a[i] = query(i, tmp);
    }
    cout << "!";
    for (int i = 1; i <= 2 * n; i++) cout << " " << a[i];
    cout << endl;
}

int main() {
    cin >> t;
    while (t--) solve();
    return 0;
}

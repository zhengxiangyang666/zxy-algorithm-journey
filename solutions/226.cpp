#include<iostream>
#include<vector>
using namespace std;
void solve() {
    int n;
    cin >> n;
    if (n == 0) {
        cout << "YES" << endl;
        return;
    }
    vector<int> a;
    int x = n;
    while (x) {
        a.push_back(x % 2);
        x >>= 1;
    }
    int pos = 0;
    while (pos < (int)a.size() && a[pos] != 1) {
        pos++;
    }
    int l = pos, r = (int)a.size() - 1;
    while (l < r) {
        if (a[l] != a[r]) {
            cout << "NO" << endl;
            return;
        }
        l++;
        r--;
    }
    if (l == r && a[l] == 1) {
        cout << "NO" << endl;
        return;
    }
    cout << "YES" << endl;
}
int main() {
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}

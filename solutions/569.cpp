#include<iostream>
#include<vector>
using namespace std;
using i64 = long long;
const int maxn = 200005;
void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    int deep = 1;
    int cur = 1;
    int pos = 1;
    while (pos< n) {
        int next = 0;
        for (int i = 0; i < cur && pos < n; i++) {
            int cnt = 1;
            while (pos + cnt<n && a[pos + cnt]>a[pos + cnt - 1])
                cnt++;
            pos += cnt;
            next += cnt;
        }
        deep++;
        cur = next;
    }
    cout << deep-1<< endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

#include <iostream>
#include<vector>
#include<map>
#include<queue>
#include<algorithm>
using namespace std;
void solve() {
    int n, k, t;
    cin >> t;
    while (t--) {
        cin >> n >> k;
        vector<int>a(n + 1);
        vector<pair<int, int>>fuck;
        long long ans = 0;
        for (int i = 1; i < n; i++) cin >> a[i];
        for (int i = 1; i <= n; i++) {
            int b = 0;
            cin >> b;
            if (b < a[i])swap(a[i], b);
            ans += b - a[i];
            fuck.push_back({ a[i],b });
        }
        sort(fuck.begin(), fuck.end());
        if (k == 0) {
            cout << ans << endl;
            continue;
        }
        bool flag == false;
        for (int i = 1; i < n; i++) {
            if (fuck[i].first <= fuck[i - 1].second) {
                flag = true;
                break;
            }
        }
        if (flag) cout << ans << endl;
        else {
            long long mn = 4e18;
            for (int i = 1; i < n; i++) {
                mn = min(mn, (long long) fuck[i].first - fuck[i - 1].second);
            }
            cout << ans + 2 * mn << endl;
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

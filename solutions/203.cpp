#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        stack<int> stk;
        for (int i = n - 1; i >= 0; --i) {
            while (!stk.empty() && a[i] > stk.top()) {
                stk.pop();
            }
            stk.push(a[i]);
        }
        cout << stk.size() << '\n';
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    string s;
    cin >> n >> s;
    vector<int> a(n + 1), sum(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        a[i] = (s[i - 1] == '(' ? 1 : -1);
        sum[i] = sum[i - 1] + a[i];
    }
    if (sum[n] != 0) {
        cout << -1 << endl;
        return;
    }
    bool hasNeg = false, hasPos = false;
    for (int i = 1; i <= n; ++i) {
        if (sum[i] < 0) hasNeg = true;
        if (sum[i] > 0) hasPos = true;
    }
    if (!(hasNeg && hasPos)) {
        cout << 1 << endl;
        for (int i = 1; i <= n; ++i) cout << 1 << ' ';
        cout << endl;
        return;
    }
    cout << 2 << endl;
    for (int i = 1; i <= n; ++i) {
        if (sum[i] < 0 || sum[i - 1] < 0) cout << 1 << ' ';
        else cout << 2 << ' ';
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n;
    string s;
    cin >> n >> s;
    vector<int> color(n, 0);
    stack<int> st;
    int cntNormal = 0, cntReverse = 0;
    for (int i = 0; i < n; ++i) {
        if (st.empty()) {
            st.push(i);
        } else {
            int top = st.top();
            if (s[top] != s[i]) {
                if (s[i] == ')') {
                    color[i] = 1;
                    color[top] = 1;
                    cntNormal++;
                    st.pop();
                } else {
                    color[i] = 2;
                    color[top] = 2;
                    cntReverse++;
                    st.pop();
                }
            } else {
                st.push(i);
            }
        }
    }
    int left = 0, right = 0;
    for (char ch : s) {
        if (ch == '(') left++;
        else right++;
    }
    if (left != right) {
        cout << -1 << endl;
        return;
    }
    if (cntNormal > 0 && cntReverse > 0) {
        cout << 2 << endl;
        for (int i = 0; i < n; ++i) {
            cout << color[i] << ' ';
        }
    } else {
        cout << 1 << endl;
        for (int i = 0; i < n; ++i) {
            cout << 1 << ' ';
        }
    }
    cout << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

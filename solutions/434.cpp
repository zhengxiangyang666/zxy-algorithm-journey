#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int getTarget(i64 pos, int n) {
    int l = 1, r = n, ans = n;
    while (l <= r) {
        int mid = (l + r) / 2;
        i64 sum = 1LL * mid * n - 1LL * mid * (mid - 1) / 2;
        if (sum >= pos) {
            ans = mid;
            r = mid - 1;
        }
        else {
            l = mid + 1;
        }
    }
    return ans;
}

void solve() {
    string s;
    i64 pos;
    cin >> s >> pos;
    int n = (int)s.length();

    int t = getTarget(pos, n);
    i64 prev = 1LL * (t - 1) * n - 1LL * (t - 1) * (t - 2) / 2;
    i64 j = pos - prev;

    int del = 0;
    stack<char> st;

    for (char c : s) {
        while (del < t - 1 && !st.empty() && st.top() > c) {
            st.pop();
            del++;
        }
        st.push(c);
    }

    while (del < t - 1) {
        st.pop();
        del++;
    }

    vector<char> vec;
    while (!st.empty()) {
        vec.push_back(st.top());
        st.pop();
    }
    reverse(vec.begin(), vec.end());
    cout << vec[j - 1] << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}

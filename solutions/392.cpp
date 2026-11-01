#include <bits/stdc++.h>
using namespace std;

char query(int a, int b, int c, int d) {
    cout << "? " << a << ' ' << b << ' ' << c << ' ' << d << endl;
    char ch;
    cin >> ch;
    return ch;
}

void solve() {
    int n;
    cin >> n;

    int mx = 0;
    for (int i = 1; i < n; ++i) {
        if (query(mx, mx, i, i) == '<') mx = i;
    }

    vector<int> st;
    st.push_back(mx);

    for (int i = 0; i < n; ++i) {
        if (i == mx) continue;
        char res = query(i, mx, st.back(), mx);
        if (res == '=') {
            st.push_back(i);
        } else if (res == '>') {
            st.clear();
            st.push_back(i);
        }
    }

    int mn = st[0];
    for (int i = 1; i < (int)st.size(); ++i) {
        if (query(mn, mn, st[i], st[i]) == '>') mn = st[i];
    }

    cout << "! " << mx << ' ' << mn << endl;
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

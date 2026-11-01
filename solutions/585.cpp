#include <bits/stdc++.h>
using namespace std;

void solve_ON() {
    int n, k;
    string s;
    cin >> n >> k >> s;

    vector<int> pref(n + 1, 0), suff(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        pref[i + 1] = pref[i] + (s[i] == '(');
    }
    for (int i = n - 1; i >= 0; --i) {
        suff[i] = suff[i + 1] + (s[i] == ')');
    }

    int best = INT_MAX, pos = -1;
    for (int i = 0; i <= n; ++i) {
        int cur = pref[i] + suff[i];
        if (cur < best) {
            best = cur;
            pos = i;
        }
    }

    int leftOpen = pref[pos];
    int rightClose = suff[pos];
    int canDelete = leftOpen + rightClose;
    int d = min(k, canDelete);
    int minMatch = max(0, best - d);
    cout << 2 * minMatch << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve_ON();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

int getMatch(const string& s) {
    int bal = 0, match = 0;
    for (char c : s) {
        if (c == '(') bal++;
        else if (bal > 0) {
            match++;
            bal--;
        }
    }
    return match;
}

void solve_O2() {
    int n, k;
    string s;
    cin >> n >> k >> s;

    int best = n;
    for (int x = 0; x <= k; ++x) {
        int y = k - x;
        string t = s;
        // 删除前 x 个 '('
        int cnt = x;
        for (int i = 0; i < (int)t.size() && cnt > 0; ++i) {
            if (t[i] == '(') {
                t.erase(t.begin() + i);
                --i;
                --cnt;
            }
        }
        // 删除后 y 个 ')'
        cnt = y;
        for (int i = (int)t.size() - 1; i >= 0 && cnt > 0; --i) {
            if (t[i] == ')') {
                t.erase(t.begin() + i);
                --cnt;
            }
        }
        int match = getMatch(t);
        best = min(best, match);
    }
    cout << 2 * best << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve_O2();
    return 0;
}

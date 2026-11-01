#include <bits/stdc++.h>
using namespace std;

struct Node {
    int head, tail, len;
};

bool cmp(const Node& a, const Node& b) {
    return a.len > b.len;
}

void solve() {
    int n, k;
    cin >> n >> k;
    vector<Node> a(k);
    for (int i = 0; i < k; i++) {
        cin >> a[i].head >> a[i].tail;
        a[i].len = a[i].tail - a[i].head + 1;
    }
    sort(a.begin(), a.end(), cmp);

    int mx = a[0].len;
    int mn = a[k - 1].len;
    int longest_line = 0;
    for (int i = 0; i < k; i++) if (a[i].len == mx) longest_line++;

    bool same = (mn == mx && k != 1);
    bool can = (longest_line >= 2 && mx - mn == 1);

    if (same || can) {
        cout << "IMPOSSIBLE\n";
        return;
    }

    vector<int> fa(n + 1, -1);
    int root = -1, p = -1;

    if (longest_line == 1) {
        for (auto &s : a) if (s.len == mx) {
            fa[s.head] = 0;
            root = s.head;
            for (int j = s.head + 1; j <= s.tail; j++) fa[j] = j - 1;
            break;
        }
        for (auto &s : a) if (s.len != mx) {
            fa[s.head] = root;
            for (int j = s.head + 1; j <= s.tail; j++) fa[j] = j - 1;
        }
    } else {
        int first = -1, second = -1;
        for (int i = 0; i < k; i++) if (a[i].len == mx) { first = i; break; }
        for (int i = 0; i < k; i++) if (a[i].len == mn && i != first) { second = i; break; }

        int l1 = a[first].head, r1 = a[first].tail;
        fa[l1] = 0;
        for (int j = l1 + 1; j <= r1; j++) fa[j] = j - 1;
        p = l1 + 1;

        if (second != -1) {
            int l2 = a[second].head, r2 = a[second].tail;
            fa[l2] = p;
            for (int j = l2 + 1; j <= r2; j++) fa[j] = j - 1;
        }

        for (int i = 0; i < k; i++) {
            if (i == first || i == second) continue;
            int l = a[i].head, r = a[i].tail;
            fa[l] = p - 1;
            for (int j = l + 1; j <= r; j++) fa[j] = j - 1;
        }
    }

    for (int i = 1; i <= n; i++) cout << fa[i] << " \n"[i == n];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; cin >> T;
    while (T--) solve();
    return 0;
}

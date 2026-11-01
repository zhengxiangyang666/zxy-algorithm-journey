#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

struct Node {
    i64 val;
    int id;
};

bool cmp(const Node& a, const Node& b) {
    return a.val < b.val;
}

void solve() {
    int n, k;
    cin >> n >> k;
    vector<Node> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i].val;
        a[i].id = i + 1;
    }
    sort(a.begin(), a.end(), cmp);

    i64 minXor = (1LL << 62);
    int idx1 = -1, idx2 = -1;
    i64 best1 = 0, best2 = 0;

    for (int i = 0; i + 1 < n; ++i) {
        i64 curXor = a[i].val ^ a[i + 1].val;
        if (curXor < minXor) {
            minXor = curXor;
            best1 = a[i].val;
            best2 = a[i + 1].val;
            idx1 = a[i].id;
            idx2 = a[i + 1].id;
        }
    }

    i64 x = 0;
    for (int bit = 0; bit < k; ++bit) {
        int b1 = (best1 >> bit) & 1;
        int b2 = (best2 >> bit) & 1;
        if (b1 == b2) {
            if (b1 == 0) x |= (1LL << bit);
        }
    }

    if (idx1 > idx2) swap(idx1, idx2);
    cout << idx1 << ' ' << idx2 << ' ' << x << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

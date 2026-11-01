#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int &x : a) cin >> x;
    for (int &y : b) cin >> y;

    int V = n + m + 2;
    vector<int> cntA(V, 0), cntB(V, 0);
    for (int x : a) if (x < V) cntA[x]++;
    for (int y : b) if (y < V) cntB[y]++;

    vector<int> divCnt(V, 0);
    for (int d = 1; d < V; ++d) {
        if (cntA[d] == 0) continue;
        for (int v = d; v < V; v += d) {
            divCnt[v] += cntA[d];
        }
    }

    i64 onlyA = 0, onlyB = 0, both = 0;
    for (int y = 1; y < V; ++y) {
        int c = cntB[y];
        if (c == 0) continue;
        int tot = divCnt[y];
        if (tot == 0) onlyB += c;
        else if (tot == n) onlyA += c;
        else both += c;
    }

    bool aliceWin;
    if (both % 2 == 0) {
        aliceWin = (onlyA > onlyB);
    } else {
        aliceWin = (onlyA >= onlyB);
    }
    cout << (aliceWin ? "Alice" : "Bob") << endl;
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

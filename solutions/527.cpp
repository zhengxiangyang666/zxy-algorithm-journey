#include <bits/stdc++.h>
using namespace std;
int n;
set<pair<int, int>> edges;
void addEdge(int a, int b) {
    if (a > b) swap(a, b);
    edges.insert({a, b});
}
vector<int> ask(int r) {
    cout << "? " << r << endl;
    vector<int> d(n + 1);
    for (int i = 1; i <= n; i++) cin >> d[i];
    return d;
}
void processDistance(const vector<int>& d, int v) {
    for (int u = 1; u <= n; u++) {
        if (d[u] == 1) {
            addEdge(v, u);
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    int root = 1;
    vector<int> dep = ask(root);
    int odd = 0, even = 0;
    for (int i = 1; i <= n; i++) {
        if (dep[i] & 1) odd++;
        else even++;
    }
    bool chooseEven = (even <= 1 + odd);
    vector<int> needQuery;
    if (chooseEven) {
        for (int i = 1; i <= n; i++) {
            if (i != root && dep[i] % 2 == 0) {
                needQuery.push_back(i);
            }
        }
    } else {
        for (int i = 1; i <= n; i++) {
            if (dep[i] & 1) {
                needQuery.push_back(i);
            }
        }
    }
    processDistance(dep, root);
    for (int v : needQuery) {
        vector<int> d = ask(v);
        processDistance(d, v);
    }
    cout << "!" << '\n';
    for (auto [u, v] : edges) {
        cout << u << ' ' << v << '\n';
    }
    return 0;
}

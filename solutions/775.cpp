#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define mp make_pair

const int MAXN = 200005;

int n;
int q[MAXN], k[MAXN], j[MAXN];
int pre[MAXN];
char who[MAXN];
bool reachable[MAXN];

main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> q[i];
    for (int i = 1; i <= n; ++i) cin >> k[i];
    for (int i = 1; i <= n; ++i) cin >> j[i];

    reachable[1] = true;
    pre[1] = 0;

    int mx_q = q[1], mx_k = k[1], mx_j = j[1];
    int last_q = 1, last_k = 1, last_j = 1;

    for (int i = 2; i <= n; ++i) {
        if (q[i] > mx_q) {
            reachable[i] = true;
            pre[i] = last_q;
            who[i] = 'q';
            mx_q = q[i];
            last_q = i;
        } else if (k[i] > mx_k) {
            reachable[i] = true;
            pre[i] = last_k;
            who[i] = 'k';
            mx_k = k[i];
            last_k = i;
        } else if (j[i] > mx_j) {
            reachable[i] = true;
            pre[i] = last_j;
            who[i] = 'j';
            mx_j = j[i];
            last_j = i;
        }
    }

    if (!reachable[n]) {
        cout << "NO\n";
        return 0;
    }

    vector<int> path;
    for (int cur = n; cur != 0; cur = pre[cur]) {
        path.pb(cur);
    }
    reverse(path.begin(), path.end());

    cout << "YES\n";
    cout << path.size() - 1 << "\n";
    for (int i = 1; i < (int)path.size(); ++i) {
        int cur = path[i];
        cout << who[cur] << " " << cur << "\n";
    }

    return 0;
}

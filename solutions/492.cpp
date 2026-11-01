#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
struct Node {
    int id, val;
};
bool cmp(const Node&a, const Node& b) {
    return a.val > b.val;
}
void solve() {
    int n, s1, s2;
    cin >> n >> s1 >> s2;
    vector<Node>r;
    for (int i = 1,val; i <= n; i++) {
        cin >> val;
        r.push_back({ i,val });
    }
    sort(r.begin(), r.end(), cmp);
    vector<int>a, b;
    int cnt1 = 0, cnt2 = 0;
    for (int i = 0; i < n; i++) {
        if ((cnt1 + 1) * s1 > (cnt2 + 1) * s2) {
            b.push_back(r[i].id);
            cnt2++;
        }
        else {
            a.push_back(r[i].id);
            cnt1++;
        }
    }
    cout << a.size() << " ";
    for (int i = 0; i < a.size(); i++) cout << a[i] << " ";
    cout << endl;
    cout << b.size() << " ";
    for (int i = 0; i < b.size(); i++)
        cout << b[i] << " ";
    cout << endl;
    
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    solve();
    return 0;
}

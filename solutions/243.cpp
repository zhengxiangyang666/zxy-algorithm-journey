#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        s = "1" + s + "1"; // 添加边界虚拟 '1'
        bool ok = true;
        for (int i = 1; i <= n; ++i) {
            if (s[i] == '0' && s[i-1] == '1' && s[i+1] == '1') {
                ok = false;
                break;
            }
        }
        if (!ok) {
            cout << "-1\n";
            continue;
        }
        vector<int> p(n + 1);
        iota(p.begin(), p.end(), 0); // p[i] = i
        int l = -1;
        for (int i = 1; i <= n; ++i) {
            if (s[i] == '0') {
                if (l == -1) l = i;
                if (s[i+1] == '1') { // 当前0段结束
                    swap(p[l], p[i]);
                    l = -1;
                }
            }
        }
        for (int i = 1; i <= n; ++i) cout << p[i] << " \n"[i == n];
    }
    return 0;
}

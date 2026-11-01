#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        string s;
        cin >> n >> s;
        i64 ans = 1LL * n * (n + 1) / 2;
        int cnt[3] = {1, 0, 0};  
        int pref = 0;
        i64 bad_mod = 0;
        for (char c : s) {
            if (c == '1') {
                pref = (pref + 1) % 3;
            } else { // c == '0'
                pref = (pref - 1 + 3) % 3;
            }
            bad_mod += cnt[pref];
            cnt[pref]++;
        }
        i64 odd = 0;
        for (int i = 0; i < n; ) {
            int j = i;
            while (j + 1 < n && s[j + 1] != s[j]) j++;
            int L = j - i + 1;
            int even = (L + 1) / 2;   
            int odd_pos = L / 2;     
            odd += 1LL * even * (even + 1) / 2 + 1LL * odd_pos * (odd_pos + 1) / 2;
            i = j + 1;
        }
        ans = ans - bad_mod - odd + n;
        cout << ans << '\n';
    }
    return 0;
}

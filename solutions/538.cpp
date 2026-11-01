#include <bits/stdc++.h>
using namespace std;
void solve() {
    int n;
    string s;
    cin >> n >> s;
    vector<int> cnt(26, 0);
    for (char c : s) cnt[c - 'a']++;
    bool ok = true;
    int same = -1;
    for (int i = 0; i < 26; ++i) {
        if (cnt[i] == 0) continue;
        if (same == -1) same = cnt[i];
        else if (cnt[i] != same) { ok = false; break; }
    }
    if (ok) {
        cout << 0 << endl << s << endl;
        return;
    }
    int best_cost = n, best_k = 0;
    vector<int> best_chosen;
    for (int k = 1; k <= n; ++k) {
        if (n % k) continue;
        int c = n / k;
        if (c > 26) continue;
        vector<pair<int, int>> freq;
        for (int i = 0; i < 26; ++i) freq.push_back({ cnt[i], i });
        sort(freq.begin(), freq.end(), greater<pair<int, int>>());
        vector<int> chosen;
        vector<int> target(26, 0);
        for (int i = 0; i < c; ++i) {
            int idx = freq[i].second;
            chosen.push_back(idx);
            target[idx] = k;
        }
        int sum = 0;
        for (int i = 0; i < 26; ++i) sum += abs(cnt[i] - target[i]);
        int cost = sum / 2;
        if (cost < best_cost) {
            best_cost = cost;
            best_k = k;
            best_chosen = chosen;
        }
    }
    string ans(n, '?');
    vector<int> need(26, 0);
    for (int ch : best_chosen) need[ch] = best_k;
    for (int i = 0; i < n; ++i) {
        int ch = s[i] - 'a';
        if (need[ch] > 0) {
            ans[i] = s[i];
            need[ch]--;
        }
    }
    for (int i = 0; i < n; ++i) {
        if (ans[i] == '?') {
            for (int ch : best_chosen) {
                if (need[ch] > 0) {
                    ans[i] = char('a' + ch);
                    need[ch]--;
                    break;
                }
            }
        }
    }
    cout << best_cost << endl << ans << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

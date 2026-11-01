#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    vector<int> odd, even;
    for (int x : a) {
        if (x & 1) odd.push_back(x);
        else even.push_back(x);
    }

    sort(odd.begin(), odd.end());
    sort(even.begin(), even.end(), greater<int>());

    vector<ll> pref_even(even.size() + 1, 0);
    for (size_t i = 0; i < even.size(); ++i)
        pref_even[i + 1] = pref_even[i] + even[i];

    int o = odd.empty() ? 0 : 1;   // 已选奇数个数
    int e = odd.empty() ? 1 : 0;   // 已选偶数个数

    for (int k = 1; k <= n; ++k) {
        if (k > 1) {
            if (e < (int)even.size()) {
                ++e;
            } else {
                if (o + 2 <= (int)odd.size() && e > 0) {
                    o += 2;
                    --e;
                } else {
                    ++o;
                }
            }
        }
        if (o & 1)
            cout << odd.back() + pref_even[e] << ' ';
        else
            cout << "0 ";
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

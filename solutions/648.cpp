#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int tong[10], tmp[10];

bool popcnt(int num, int& sum) {
    sum = 0;
    int t = num;
    while (t) {
        int d = t % 10;
        tmp[d]--;
        sum += d;
        t /= 10;
    }
    for (int d = 0; d <= 9; ++d) {
        if (tmp[d] < 0) return false;
    }
    return true;
}

void solve() {
    string s;
    cin >> s;
    int n = (int)s.size();
    if (n == 1) {
        cout << s << '\n';
        return;
    }

    for (int i = 0; i < 10; ++i) tong[i] = 0;      // 循环清零
    for (char c : s) tong[c - '0']++;

    for (int i = n * 9; i >= 0; --i) {
        int num = i;
        bool flag = true;

        queue<int> st;
        st.push(i);
        for (int d = 0; d < 10; ++d) tmp[d] = tong[d];   // 循环拷贝

        while (num >= 10 && flag) {
            int sum;
            if (!popcnt(num, sum)) {
                flag = false;
                break;
            }
            num = sum;
            st.push(sum);
        }

        if (!flag) continue;

        tmp[num]--;
        for (int d = 0; d <= 9; ++d) {
            if (tmp[d] < 0) {
                flag = false;
                break;
            }
        }
        if (!flag) continue;

        int sum_rem = 0;
        for (int d = 0; d <= 9; ++d) sum_rem += tmp[d] * d;

        if (sum_rem == i) {
            for (int d = 1; d <= 9; ++d) {
                for (int c = 0; c < tmp[d]; ++c) cout << d;
            }
            for (int c = 0; c < tmp[0]; ++c) cout << '0';
            while (!st.empty()) {
                cout << st.front();
                st.pop();
            }
            cout << '\n';
            break;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();

    return 0;
}

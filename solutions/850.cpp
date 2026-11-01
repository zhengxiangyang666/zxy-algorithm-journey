#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void add(vector<int>& bits, i64 k) {
    int carry = 0;
    int len = bits.size();
    for (int i = 0; i < len; ++i) {
        int bit = (i < 63) ? ((k >> i) & 1LL) : 0;
        int sum = bits[i] + bit + carry;
        bits[i] = sum & 1;
        carry = sum >> 1;
    }
}

void sub(vector<int>& bits, i64 k) {
    int borrow = 0;
    int len = bits.size();
    for (int i = 0; i < len; ++i) {
        int bit = (i < 63) ? ((k >> i) & 1LL) : 0;
        int diff = bits[i] - bit - borrow;
        if (diff < 0) {
            diff += 2;
            borrow = 1;
        } else {
            borrow = 0;
        }
        bits[i] = diff;
    }
}

void solve() {
    int n, q;
    cin >> n >> q;
    string s;
    cin >> s;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        a[i] = (s[i - 1] == 'H') ? 1 : 0;
    }

    while (q--) {
        int op, p;
        i64 k;
        cin >> op >> p >> k;

        if (op == 1 || op == 2) {
            int len = n - p + 1;
            vector<int> bits(len);
            for (int i = 0; i < len; ++i) bits[i] = a[p + i];
            if (op == 1) add(bits, k);
            else sub(bits, k);
            for (int i = 0; i < len; ++i) a[p + i] = bits[i];
        } else {
            int len = p;
            vector<int> bits(len);
            for (int i = 0; i < len; ++i) bits[i] = a[p - i];
            if (op == 3) add(bits, k);
            else sub(bits, k);
            for (int i = 0; i < len; ++i) a[p - i] = bits[i];
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << (a[i] ? 'H' : 'N');
    }
    cout << endl;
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

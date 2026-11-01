#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    vector<int> col, len;

    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && a[j] == a[i]) j++;

        col.push_back(a[i]);
        len.push_back(j - i);

        i = j;
    }

    int m = col.size();
    int ans = m;

    // 判断是否能达到 m + 2
    bool canAdd2 = false;
    for (int i = 0; i + 1 < m; i++) {
        if (len[i] >= 2 && len[i + 1] >= 2) {
            canAdd2 = true;
            break;
        }
    }

    if (canAdd2) {
        cout << m + 2 << '\n';
        return 0;
    }

    // 判断是否能达到 m + 1
    bool canAdd1 = false;
    for (int i = 0; i < m; i++) {
        if (len[i] < 2) continue;

        bool leftOk = false, rightOk = false;

        // 和左边段交换
        if (i > 0 && (i - 2 < 0 || col[i - 2] != col[i])) {
            leftOk = true;
        }

        // 和右边段交换
        if (i + 1 < m && (i + 2 >= m || col[i + 2] != col[i])) {
            rightOk = true;
        }

        if (leftOk || rightOk) {
            canAdd1 = true;
            break;
        }
    }

    if (canAdd1) cout << m + 1 << '\n';
    else cout << m << '\n';

    return 0;
}

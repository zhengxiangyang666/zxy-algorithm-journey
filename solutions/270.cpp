#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x, y;
    cin >> n >> x >> y;
    vector<int> p(n);
    for (int i = 0; i < n; i++) cin >> p[i];

    // 提取 A 和 B
    vector<int> A(p.begin() + x, p.begin() + y);
    vector<int> B;
    for (int i = 0; i < x; i++) B.push_back(p[i]);
    for (int i = y; i < n; i++) B.push_back(p[i]);

    int m = A.size();
    if (m > 0) {
        // 找到最小元素的下标（唯一）
        int min_idx = 0;
        for (int i = 1; i < m; i++) {
            if (A[i] < A[min_idx]) min_idx = i;
        }
        // 构造旋转后的 A
        vector<int> rotatedA(m);
        for (int i = 0; i < m; i++) {
            rotatedA[i] = A[(min_idx + i) % m];
        }
        A = move(rotatedA);
    }

    // 找到插入位置：B 中第一个大于 A[0] 的元素之前
    int pos = B.size();
    if (m > 0) {
        int firstA = A[0];
        for (int i = 0; i < (int)B.size(); i++) {
            if (B[i] > firstA) {
                pos = i;
                break;
            }
        }
    }

    // 输出
    for (int i = 0; i < pos; i++) cout << B[i] << ' ';
    for (int v : A) cout << v << ' ';
    for (int i = pos; i < (int)B.size(); i++) {
        cout << B[i] << " \n"[i == (int)B.size()-1];
    }
    if (B.empty() && A.empty()) cout << '\n';

    return 0;
}

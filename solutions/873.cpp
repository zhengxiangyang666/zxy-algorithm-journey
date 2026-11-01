#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 200005;
int a[N], pre[N], nxt[N], st[N];

void solve(){
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];

    int top = 0;
    for (int i = 1; i <= n; i++){
        while (top && a[st[top]] < a[i]) top--;
        pre[i] = st[top];
        st[++top] = i;
    }

    top = 0;
    for (int i = n; i >= 1; i--){
        while (top && a[st[top]] <= a[i]) top--;
        nxt[i] = top ? st[top] : n + 1;
        st[++top] = i;
    }

    i64 ans = 0;
    for (int i = 1; i <= n; i++){
        if (pre[i] && a[pre[i]] == a[i]) continue;
        if (!pre[i] && nxt[i] == n + 1) continue;
        ans += (i64)(nxt[i] - pre[i] - 1);
    }
    cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
}

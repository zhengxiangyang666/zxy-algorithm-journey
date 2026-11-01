#include<bits/stdc++.h>
using namespace std;
int t, n, x, sum;
int ask(int op, int l, int r){ // 查询函数 
	cout << op << ' ' << l << ' ' << r << endl;
	cin >> x;
	return x;
}
void solve(){
	cin >> n; 
	int diff = ask(2, 1, n) - n * (n + 1) / 2;
	int l = 1, r = n;
	int ans = -1;  // 初始化答案变量
	while(l < r){
		int mid = (l + r) / 2;
		if(ask(1, 1, mid) == ask(2, 1, mid)){  
			l = mid + 1; // 相等：还没碰到 l，往后走 
		} else {
			ans = mid;   // 在二分过程中记录答案（候选）
			r = mid;     // 不相等，碰到了，收缩区间以找到 l 
		}
	}
	// 如果循环中从未进入 else（理论上不会，但安全起见），则答案就是最终的 l
	if(ans == -1) ans = l;
	cout << "! " << ans << ' ' << diff + ans - 1 << endl;
}
int main(){
	cin >> t;
	while(t--){
		solve();
	}
}

#include<iostream>
#include<vector>
using namespace std;

const int MAXN = 2 * 1e5 + 5;
int n, T;
int p[MAXN], a[MAXN];

void solve(){
	cin >> n;
	for(int i = 1;i <= n;i ++){
		cin >> p[i];
	}
	vector<int> b;
	for(int i = 1;i <= n;i ++){
		cin >> a[i];
		if(i == 1 || a[i] != a[i - 1]){
			b.push_back(a[i]);
		}
	}

	int j = 0;
	for(int i = 1;i <= n && j < b.size();i ++){
		if(p[i] == b[j]){
			j ++;
		}
	}
	if(j == b.size()){
		cout << "YES\n";
	}
	else{
		cout << "NO\n";
	}
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	while(T--){
		solve();
	}
	return 0;
}


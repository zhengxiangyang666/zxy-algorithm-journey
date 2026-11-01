#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve(){
    i64 n;
    cin>>n;
    i64 c=1;
    while(n%c==0) c++;
    for(i64 i=0;i<n;i++) cout<<char('a'+i%c);
    cout<<"\n";
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 t;
    cin>>t;
    while(t--) solve();
    return 0;
}

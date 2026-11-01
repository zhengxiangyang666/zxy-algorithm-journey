#include <bits/stdc++.h>
using namespace std;
void solve() {
    int n;
    cin >> n;
    string a,b;
    cin>>a>>b;
    int leftsum=0,rightsum=0;
    for(char c:a){
        if(c=='(')
        leftsum++;
        else rightsum++;
    }
    for(char c:b){
        if(c=='(')
        leftsum++;
        else rightsum++;
    }
    if(leftsum!=rightsum)
    {   cout<<"NO"<<endl;
    return ;}
    int pre_a=0,pre_b=0;
    for(int i=0;i<n;i++){
        if(a[i]=='('&&b[i]=='(')
        {pre_a++;
        pre_b++;}
       else  if(a[i]==')'&&b[i]==')')
        {pre_b--;
        pre_a--;
        if(pre_b<0||pre_a<0)
        {cout<<"NO"<<endl;
         return ;}
        }
        else if(a[i]=='('&&b[i]==')'){
            if(pre_a<=pre_b)
            {
                pre_a++;
                pre_b--;
            }
            else{
                pre_a--;
                pre_b++;
            }
            if(pre_a<0||pre_b<0){
                cout<<"NO"<<endl;
                return ;
            }
        }
        else{
            if(pre_a<=pre_b){
                pre_a++;
                pre_b--;
            }
            else{
                pre_b++;
                pre_a--;
            }
            if(pre_a<0||pre_b<0){
                cout<<"NO"<<endl;
                return ;
            }
        }
    }
    if(pre_a==0&&pre_b==0){
        cout<<"YES"<<endl;
        }
    else cout<<"NO"<<endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

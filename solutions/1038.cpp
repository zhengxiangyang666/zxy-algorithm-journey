#include <bits/stdc++.h>
using namespace std;
struct Node{
    long long x,y;
    long long operator *(const Node& other)const{ return x*other.x+y*other.y; }
    long long operator ^(const Node& other)const{ return x*other.y-y*other.x; }
    Node operator +(const Node& other)const{ return {x+other.x,y+other.y}; }
    Node operator -(const Node& other)const{ return {x-other.x,y-other.y}; }
};
int n;
vector<Node>p;
int half(const Node&p){ //极角排序
    return (p.y>0||(p.y==0&&p.x>0))?0:1;
}
double len(const Node&a){
    return 1.0*a.x*a.x+1.0*a.y*a.y;
}
bool cmp(const Node&a,const Node&b){
    if(half(a)!=half(b)) return half(a)<half(b);
    long long c=a^b;
    if(c!=0) return c>0;
    return len(a)<len(b);
}
void solve(){
    cin>>n;
    p.resize(2*n);
    for(int i=0;i<n;i++) cin>>p[i].x>>p[i].y;
    sort(p.begin(),p.begin()+n,cmp);
    for(int i=0;i<n;i++) p[i+n]=p[i];
    int best=0,j=0;
    for(int i=0;i<n;i++){
        while(j<i+n){
            long long c=p[i]^p[j],d=p[i]*p[j];
            if(c<0||(c==0&&d<0)) break;
            j++;
        }
        best=max(best,j-i);
    }
    cout<<n-best<<"\n";
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    solve();
    return 0;
}

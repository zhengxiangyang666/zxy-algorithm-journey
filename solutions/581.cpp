void solve()
{
	string s;
    cin>>n>>s;
    int l=0,r=n-1;
    while(l<n&&s[l]=='0') l++;   // 去掉前缀0和后缀1
    while(r>=0&&s[r]=='1') r--;
    if(l>r){
    	cout<<"Bob"<<'\n';
    	return;
    } 
    while(r>=l){    // 不断取10块对
    	int x=0,y=0;
	    while(s[r]=='0'&&r>=l) r--,x++;
	    while(s[r]=='1'&&r>=l) r--,y++;
	    if(!(x%2==0&&y%2==0)){   // 判断A的必胜态
	    	cout<<"Alice"<<'\n';
	    	return;
	    }
    }
    cout<<"Bob"<<'\n';
}


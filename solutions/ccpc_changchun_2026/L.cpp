#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10,INF=0x3f3f3f3f;
int T,n;
char s[N];
vector<int>w;
int sol(){
    n=strlen(s+1);
    w.clear();
    int pre=-INF,sum=0;
    for(int i=1;i<=n;++i){
        if(s[i]=='1'){
            sum++;
            if(i-pre==2)w.back()++;
            else w.push_back(1);
            pre=i;
        }
    }
    if(!sum)return 1;
    int p=max_element(w.begin(),w.end())-w.begin();
    int mx=w[p],one=max(sum%2,2*mx-sum);//最后剩的1的个数
    if(!one)return 1;
    if(2*mx>sum){
        int ans=2*one+1;
        if(p==0 && s[1]=='1')ans--;
        if(p==(int)w.size()-1 && s[n]=='1')ans--;
        return ans;
    }
    if(s[1]=='1' || s[n]=='1')return 2;
    return 3;
}
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%s",s+1);
        printf("%d\n",sol());
    }
}

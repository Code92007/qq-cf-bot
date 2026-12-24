#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,p[N];
char a[N],b[N],c[N];
vector<int> cuts;
void first(int m,int offset){
    int last=0;
    for(int i=1;i<=m;++i){
        if(a[i]!='1' && i!=m)continue;
        for(int x=m-i+1;x<=m-last;++x){
            p[++offset]=x;
        }
        last=i;
    }
}
void last(int m,int offset){
    int len=0,id=0;
    for(int i=1;i<=m;++i){
        if(c[n-i]!='1' && i!=m)continue;
        for(int x=m-i+1;x<=m-len;++x){
            p[offset+m-id]=offset+m+1-x;
            ++id;
        }
        len=i;
    }
}
bool setone(char &x){
    if(x=='0')return false;
    x='1';
    return true;
}
bool solve(){
    if(a[1]=='0' || a[n]=='0' || b[1]=='0' || b[n]=='0')return false;
    for(int i=1;i<n;++i){
        c[i]=b[i+1];
    }
    c[0]='1';
    a[1]=a[n]=c[n-1]='1';
    int l=n,r=0;
    for(int i=1;i<n;++i){
        if(c[i]=='1')l=min(l,i);
        if(a[i]=='1')r=i;
    }
    for(int i=1;i<n;++i){
        if(a[i]=='1' && i>l && !setone(c[i]))return false;
        if(c[i]=='1' && i<r && !setone(a[i]))return false;
    }
    cuts.clear();
    for(int i=1;i<n;++i){
        if(a[i]=='1' && c[i]=='1')cuts.push_back(i);
    }
    if(cuts.empty() && l-r==1){
        if(c[r]!='0'){
            c[r]='1';
            cuts.push_back(r);
        }
        else if(a[l]!='0'){
            a[l]='1';
            cuts.push_back(l);
        }
        else return false;
    }
    if(!cuts.empty()){
        first(cuts.front(),0);
        for(int i=0;i+1<(int)cuts.size();++i){
            int l=cuts[i]+1,r=cuts[i+1];
            for(int j=l;j<r;++j){
                p[j]=j+1;
            }
            p[r]=l;
        }
        last(n-cuts.back(),cuts.back());
    }
    else{
        first(r,0);
        for(int i=1;i<=r;++i){
            ++p[i];
        }
        int m=n-l;
        last(m,r+1);
        for(int i=m;i;--i){
            p[l+i]=p[r+1+i];
        }
        p[r+1]=n;
        for(int i=r+2,x=n-(l-r)+2;i<l;++i,++x){
            p[i]=x;
        }
        p[l]=1;
    }
    int lo=n+1,hi=0;
    for(int i=1;i<=n;++i){
        lo=min(lo,p[i]);hi=max(hi,p[i]);
        bool ok=hi-lo+1==i;
        if(a[i]!='?' && ok!=(a[i]=='1'))return false;
    }
    lo=n+1;hi=0;
    for(int i=n;i>1;--i){
        lo=min(lo,p[i]);hi=max(hi,p[i]);
        bool ok=hi-lo+1==n-i+1;
        if(c[i-1]!='?' && ok!=(c[i-1]=='1'))return false;
    }
    return true;
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d%s%s",&n,a+1,b+1);
        if(!solve())puts("-1");
        else{
            for(int i=1;i<=n;++i){
                printf("%d%c",p[i],i==n?'\n':' ');
            }
        }
    }
    return 0;
}

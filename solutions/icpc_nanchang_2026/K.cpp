#include<bits/stdc++.h>
using namespace std;
const int N=2e6+5;
int n,m,p,c[N],f[N],q[N];
char s[N];

bool sol(){
    scanf("%d%d%d%s",&n,&m,&p,s+1);
    for(int i=1;i<=n+m;++i){
        c[i]=c[i-1]+(i>n || s[i]=='0');
    }
    int l=0,r=0,sum=0,t=0;
    f[0]=0;
    for(int j=m;j<=n+m;++j){
        int i=j-m,b=j-j%m;
        if(j==b){
            sum+=min(p,m-c[b]+c[b-m]);
        }
        if(i==0 || (i>=m && f[i]<=p)){
            int d=b-i-c[b]+c[i];
            f[i]=i+min(p-f[i],d)-sum;
        }
        else f[i]=-1;
        while(t<=i && c[j]-c[t]>=m-p){
            int x=t++;
            if(f[x]<0)continue;
            while(l<r && f[q[r-1]]<=f[x]){
                --r;
            }
            q[r++]=x;
        }
        while(l<r && c[j]-c[q[l]]>m){
            ++l;
        }
        f[j]=p+1;
        if(l==r)continue;
        int need=max(0,j-m-sum-f[q[l]]);
        if(need<=p && need<=j-b-c[j]+c[b]){
            f[j]=need;
            if(j>=n)return true;
        }
    }
    return false;
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        puts(sol()?"YES":"NO");
    }
    return 0;
}

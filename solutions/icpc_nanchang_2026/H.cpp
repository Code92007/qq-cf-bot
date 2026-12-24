#include<bits/stdc++.h>
using namespace std;
const int N=605,mod=1e9+7;
int n,m,c[N][N],id[N][N],dp[N],g[N],w[N],lcp[N][N];
char s[N];

int modpow(int x,int n,int mod){
    int res=1;
    for(;n;x=1ll*x*x%mod,n>>=1)
        if(n&1)res=1ll*res*x%mod;
    return res;
}

int ways(int x,int y){
    if(!y)return x==0;
    return x>=y?c[x-1][y-1]:0;
}

int main(){
    scanf("%d%d%s",&n,&m,s+1);
    for(int i=0;i<=n;++i){
        c[i][0]=1;
        for(int j=1;j<=i;++j){
            c[i][j]=(c[i-1][j]+c[i-1][j-1])%mod;
        }
    }
    for(int i=n;i>=1;--i){
        for(int j=n;j>i;--j){
            if(s[i]==s[j])lcp[i][j]=lcp[i+1][j+1]+1;
        }
    }
    for(int i=1;i<=n;++i){
        int len=0;
        for(int j=1;j<i;++j){
            while(len<lcp[j][i]){
                id[++len][i]=j;
            }
        }
        for(int d=len+1;i+d-1<=n;++d){
            id[d][i]=i;
        }
    }
    dp[0]=1;
    for(int i=1;i<=m;++i){
        memset(g,0,sizeof g);
        for(int d=1;d<=n-m+1;++d){
            int r=n-(m-i)-d+1;
            for(int j=i;j<=r;++j){
                w[id[d][j]]=0;
            }
            for(int j=i;j<=r;++j){
                int &v=w[id[d][j]];
                int a=ways(j-1,i-1),b=ways(n-j-d+1,m-i);
                v=(v+1ll*a*b)%mod;
            }
            for(int j=i;j<=r;++j){
                int &v=g[j+d-1];
                v=(v+1ll*dp[j-1]*w[id[d][j]])%mod;
            }
        }
        swap(dp,g);
    }
    int inv=modpow(ways(n,m),mod-2,mod);
    printf("%d\n",int(1ll*dp[n]*modpow(inv,m,mod)%mod));
    return 0;
}

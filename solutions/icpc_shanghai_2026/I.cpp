#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5005,mod=998244353;
int n,m,dp[6][N],f[N],g[N],iv[N*2],t[N],rhs[N][4];
int a[6][4],b[6][5];
int p[]={1,0,2,0,1},h[]={1,0,-4,0,-1};

int norm(ll x){
    x%=mod;
    if(x<0)x+=mod;
    return x;
}

int main(){
    scanf("%d%d",&n,&m);
    iv[1]=1;
    for(int i=2;i<=2*n;++i){
        iv[i]=mod-1ll*(mod/i)*iv[mod%i]%mod;
    }
    // h=(1+v^2)^2 t'; p=(1+v^2)^2.
    for(int d=0;d<=4;++d){
        a[d][3]+=p[d];a[d][1]-=p[d];
        b[d][4]+=h[d];b[d][2]+=h[d];
        b[d+1][3]-=h[d];b[d+1][1]-=h[d];
    }
    a[1][2]=a[1][0]=1;
    a[5][2]=a[5][0]=-1;
    for(int i=1;i<=n;++i){
        t[i]=(i==1)-(i==3);
        if(i>=2)t[i]-=t[i-2];
    }
    for(int i=1;i<=n;++i){
        int x=i<=5?h[i-1]:0,y=0;
        for(int d=0;d<=4 && d<=i;++d){
            y+=h[d]*t[i-d];
            if(i>d)y-=h[d]*t[i-d-1];
        }
        rhs[i][1]=-x;
        rhs[i][2]=-x-y;
        rhs[i][3]=x;
    }
    for(int i=1;i<=n;++i){
        int *row=dp[i%6];
        for(int j=0;j<=i;++j){
            ll z=j>=2?(ll)(i-j+2)*row[j-2]:0;
            for(int d=1;d<=5 && d<i;++d){
                int *old=dp[(i-d)%6];
                for(int k=-1;k<=2;++k){
                    int c=j-k;
                    if(c<0 || c>i-d)continue;
                    int v=a[d][k+1]*(i-d)-b[d][k+2]*c;
                    z+=(ll)v*old[c];
                }
            }
            if(j<=2)z-=rhs[i][j+1];
            row[j]=(ll)norm(z)*iv[i+j]%mod;
        }
        if(i>=m)f[i]=row[m];
    }
    // g=((1+v^2)exp(K))^n.  v*p*g'=n*(p-(1-v)*h)*g.
    g[0]=1;
    for(int i=1;i<=n;++i){
        ll z=0;
        for(int d=1;d<=5 && d<=i;++d){
            int x=d<=4?p[d]:0,y=d<=4?h[d]:0;
            z+=(ll)(n*(x-y+h[d-1])-x*(i-d))*g[i-d];
        }
        g[i]=(ll)norm(z)*iv[i]%mod;
    }
    ll ans=0;
    for(int i=1;i<=n;++i){
        ans=(ans+(ll)i*f[i]%mod*g[n-i])%mod;
    }
    ans=ans*iv[n]%mod;
    for(int i=2;i<n;++i){
        ans=ans*i%mod;
    }
    printf("%lld\n",ans);
    return 0;
}

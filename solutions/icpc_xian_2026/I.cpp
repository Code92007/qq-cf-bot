#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1000010,M=7260,mod=1000000123;
int p[N],cnt,f[5][M],g[5][M];
bool vis[N];
int q[5]={2,3,11,2089,7253};
ll w[5];
ll n,m;

ll power(ll a,ll b,ll md) {
    ll res=1;
    a%=md;
    while(b) {
        if(b&1) {
            res=res*a%md;
        }
        a=a*a%md;
        b>>=1;
    }
    return res;
}

void init() {
    for(int i=2;i<N;i++) {
        if(!vis[i]) {
            p[++cnt]=i;
        }
        for(int j=1;j<=cnt&&1ll*i*p[j]<N;j++) {
            vis[i*p[j]]=true;
            if(i%p[j]==0) {
                break;
            }
        }
    }
    for(int i=0;i<5;i++) {
        f[i][0]=1;
        for(int j=1;j<q[i];j++) {
            f[i][j]=1ll*f[i][j-1]*j%q[i];
        }
        g[i][q[i]-1]=power(f[i][q[i]-1],q[i]-2,q[i]);
        for(int j=q[i]-1;j>=1;j--) {
            g[i][j-1]=1ll*g[i][j]*j%q[i];
        }
        ll x=(mod-1)/q[i];
        w[i]=x*power(x,q[i]-2,q[i])%(mod-1);
    }
}

ll C(ll a,ll b) {
    if(a<b) {
        return 0;
    }
    ll res=0;
    for(int i=0;i<5;i++) {
        ll x=a,y=b,v=1;
        while(x||y) {
            int u=x%q[i],t=y%q[i];
            if(u<t) {
                v=0;
                break;
            }
            v=v*f[i][u]%q[i]*g[i][t]%q[i]*g[i][u-t]%q[i];
            x/=q[i];
            y/=q[i];
        }
        res=(res+v*w[i])%(mod-1);
    }
    return res;
}

void factor(ll x,map<ll,int>& a) {
    for(int i=1;i<=cnt&&1ll*p[i]*p[i]<=x;i++) {
        while(x%p[i]==0) {
            a[p[i]]++;
            x/=p[i];
        }
    }
    if(x>1) {
        a[x]++;
    }
}

ll calc(ll p,int k,ll d) {
    ll a=n/d,res=0;
    if(p==2) {
        ll c=2*(n/(2*d));
        res=d%(mod-1)*C(c,m)%(mod-1);
        if(n%(2*d)==1) {
            res=(res+C(c+1,m)-C(c,m)+mod-1)%(mod-1);
        }
        return res;
    }
    ll z=1;
    for(int i=0;i<k/2;i++) {
        z*=p;
    }
    res=C(a*z,m);
    ll r=1;
    for(int i=0;2*i<k;i++) {
        ll c=d/r/r/p*((p-1)/2);
        res=(res+c%(mod-1)*C(a*2*r,m))%(mod-1);
        r*=p;
    }
    if(n%d==1) {
        res=(res+C(2*a+1,m)-C(2*a,m)+mod-1)%(mod-1);
    }
    return res;
}

int main() {
    init();
    int T;
    scanf("%d",&T);
    while(T--) {
        scanf("%lld%lld",&n,&m);
        map<ll,int> a;
        factor(n,a);
        factor(n-1,a);
        a[2]--;
        ll ans=1;
        for(auto [p,k]:a) {
            if(!k) {
                continue;
            }
            if(p==mod) {
                if(m<=2*(n/mod)+(n%mod==1)) {
                    ans=0;
                    break;
                }
                continue;
            }
            ll e=0,d=1;
            for(int i=1;i<=k;i++) {
                d*=p;
                e=(e+calc(p,i,d))%(mod-1);
            }
            ans=ans*power(p,e,mod)%mod;
        }
        printf("%lld\n",ans);
    }
    return 0;
}

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353,N=400005;
ll fact[N],invfact[N];
ll power(ll a,ll b) {
    ll r=1;
    for(;b;b>>=1,a=a*a%mod) {
        if(b&1) {
            r=r*a%mod;
        }
    }
    return r;
}
ll choose(int n,int k) {
    return k<0 || k>n || n<0
               ?0
               :fact[n]*invfact[k]%mod*invfact[n-k]%mod;
}
int main() {

    fact[0]=1;
    for(int i=1;i<N;++i) {
        fact[i]=fact[i-1]*i%mod;
    }
    invfact[N-1]=power(fact[N-1],mod-2);
    for(int i=N-1;i;--i) {
        invfact[i-1]=invfact[i]*i%mod;
    }
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,k;
        scanf("%d%d",&n,&k);
        vector<int>a(n);
        for(int&x:a) {
            scanf("%d",&x);
        }
        vector<vector<int>>g(n);
        for(int i=1,u,v;i<n;++i) {
            scanf("%d%d",&u,&v);
            --u;
            --v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        vector<int>fa(n,-1),order,stack{0},tin(n),sz(n,1),mx=a;
        fa[0]=0;
        while(!stack.empty()) {
            int u=stack.back();
            stack.pop_back();
            tin[u]=order.size();
            order.push_back(u);
            for(int v:g[u]) {
                if(v!=fa[u]) {
                    fa[v]=u;
                    stack.push_back(v);
                }
            }
        }
        for(int i=n-1;i>0;--i) {
            int u=order[i],p=fa[u];
            sz[p]+=sz[u];
            mx[p]=max(mx[p],mx[u]);
        }
        vector<int>pre(n+1),suf(n+1);
        for(int i=0;i<n;++i) {
            pre[i+1]=max(pre[i],a[order[i]]);
        }
        for(int i=n-1;i>=0;--i) {
            suf[i]=max(suf[i+1],a[order[i]]);
        }
        ll ans=0;
        for(int u=1;u<n;++u) {
            int s=sz[u],outside=max(pre[tin[u]],suf[tin[u]+s]);
            ans=(ans+ll(mx[u])*choose(n-s-1,k-s+1))%mod;
            ans=(ans+ll(outside)*choose(s-1,k-(n-s)+1))%mod;
        }
        printf("%lld\n",ans*power(choose(n-1,k),mod-2)%mod);
    }
}

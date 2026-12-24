#include<bits/stdc++.h>
using namespace std;

static constexpr int mod=998244353;

int mp(int a,int e) {
    int res=1;
    while(e>0) {
        if(e&1) {
            res=1LL*res*a%mod;
        }
        a=1LL*a*a%mod;
        e>>=1;
    }
    return res;
}

int main() {

    int N,M,k;
    scanf("%d%d%d",&N,&M,&k);

    if(k>N) {
        printf("%d\n",0);
        return 0;
    }

    const int d=N-k;
    const int T=d+1;
    const int limit=(M+1)*T;

    vector<int>fact(limit+1),if1(limit+1);
    fact[0]=1;
    for(int i=1;i<=limit;++i) {
        fact[i]=1LL*fact[i-1]*i%mod;
    }
    if1[limit]=mp(fact[limit],mod-2);
    for(int i=limit;i>=1;--i) {
        if1[i-1]=1LL*if1[i]*i%mod;
    }

    auto binom=[&](int n,int r) -> int {
        if(r<0 || r>n) {
            return 0;
        }
        return 1LL*fact[n]*if1[r]%mod*if1[n-r]%mod;
    };

    vector<int>inv(N+1);
    inv[1]=1;
    for(int i=2;i<=N;++i) {
        inv[i]=mod-1LL*(mod/i)*inv[mod%i]%mod;
    }

    // F(x) = B(x) / x, so f[i] = b[i + 1].
    vector<int>f(d+1);
    for(int n=1;n<=T;++n) {
        int c=0;
        const int mj=(M*n-1)/(2*M+1);
        for(int j=0;j<=mj;++j) {
            const int top=(M+1)*n-2-(2*M+1)*j;
            const int term=1LL*binom(n,j)*binom(top,n-1)%mod;
            if(j&1) {
                c-=term;
                if(c<0) {
                    c+=mod;
                }
            }
            else {
                c+=term;
                if(c>=mod) {
                    c-=mod;
                }
            }
        }
        f[n-1]=1LL*c*inv[n]%mod;
    }

    // G(x) = F(x)^k, using F G' = k F' G.
    vector<int>g(d+1);
    g[0]=1;
    for(int t=1;t<=d;++t) {
        int sum=0;
        for(int i=1;i<=t;++i) {
            int v=(k+1)*i-t;
            if(v<0) {
                v+=mod;
            }
            const int term=1LL*v*f[i]%mod*g[t-i]%mod;
            sum+=term;
            if(sum>=mod) {
                sum-=mod;
            }
        }
        g[t]=1LL*sum*inv[t]%mod;
    }

    const int ans=1LL*N*inv[k]%mod*g[d]%mod;
    printf("%d\n",ans);
    return 0;
}

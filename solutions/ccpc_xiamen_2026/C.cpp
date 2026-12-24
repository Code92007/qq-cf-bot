#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr int mod=998244353;

int mp(ll base,ll exp) {
    base%=mod;
    ll res=1;
    while(exp>0) {
        if(exp&1LL) {
            res=res*base%mod;
        }
        base=base*base%mod;
        exp>>=1LL;
    }
    return static_cast<int>(res);
}

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        ll k;
        scanf("%d%lld",&n,&k);

        // dp[d]: permutations of the current length with d inversions.
        vector<int>dp(1,1);
        for(int len=2;len<=n;++len) {
            int om=static_cast<int>(dp.size())-1;
            int nm=om+len-1;
            vector<int>nd(nm+1,0);
            int window=0;

            for(int d=0;d<=nm;++d) {
                if(d<=om) {
                    window+=dp[d];
                    if(window>=mod) {
                        window-=mod;
                    }
                }
                if(d>=len) {
                    // Here 0 <= d-len < old_max, so the index is valid.
                    window-=dp[d-len];
                    if(window<0) {
                        window+=mod;
                    }
                }
                nd[d]=window;
            }
            dp.swap(nd);
        }

        int N=n*(n-1)/2;
        int numerator=0;
        for(int d=0;d<=N;++d) {
            int val=mp(N-d,k);
            int term=static_cast<int>(1LL*dp[d]*val%mod);
            numerator+=term;
            if(numerator>=mod) {
                numerator-=mod;
            }
        }

        int in=mp(N,mod-2);
        int di=mp(in,k);
        int ans=static_cast<int>(1LL*numerator*di%mod);
        printf("%d\n",ans);
    }
    return 0;
}

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353;
ll power(ll a,ll b) {
    ll r=1;
    for(;b;b>>=1,a=a*a%mod) {
        if(b&1) {
            r=r*a%mod;
        }
    }
    return r;
}
ll ew(const vector<int>&a,const vector<int>&b,int dis,
      const vector<ll>&inv) {
    int p=int(a.size());
    vector<int>u(p),cuts;
    for(int i=0;i<p;++i) {
        u[i]=b[i]-dis;
        if(a[i]>u[i]) {
            return 0;
        }
        cuts.push_back(a[i]);
        cuts.push_back(u[i]+1);
    }
    sort(cuts.begin(),cuts.end());
    cuts.erase(unique(cuts.begin(),cuts.end()),cuts.end());
    vector<ll>dp(p+1);
    dp[0]=1;
    for(int t=0;t+1<int(cuts.size());++t) {
        int l=cuts[t],r=cuts[t+1],len=r-l;
        vector<ll>choose(p+1),next=dp;
        choose[0]=1;
        for(int h=1;h<=p && h<=len;++h) {
            choose[h]=choose[h-1]*(len-h+1)%mod*inv[h]%mod;
        }
        for(int k=0;k<p;++k) {
            if(dp[k] && u[k]>=r-1) {
                for(int h=1;k+h<=p && h<=len;++h) {
                    if(a[k+h-1]>l) {
                        break;
                    }
                    next[k+h]=(next[k+h]+dp[k]*choose[h])%mod;
                }
            }
        }
        dp.swap(next);
    }
    return dp[p];
}
ll det(vector<vector<ll>>a) {
    int n=int(a.size());
    ll ans=1;
    for(int c=0;c<n;++c) {
        int pivot=c;
        while(pivot<n && a[pivot][c]==0) {
            ++pivot;
        }
        if(pivot==n) {
            return 0;
        }
        if(pivot!=c) {
            swap(a[pivot],a[c]);
            ans=(mod-ans)%mod;
        }
        ans=ans*a[c][c]%mod;
        ll inv=power(a[c][c],mod-2);
        for(int i=c+1;i<n;++i) {
            if(a[i][c]) {
                ll factor=a[i][c]*inv%mod;
                for(int j=c;j<n;++j) {
                    a[i][j]=(a[i][j]-factor*a[c][j]%mod+mod)%mod;
                }
            }
        }
    }
    return ans;
}
int main() {

    int n,r,p;
    scanf("%d%d%d",&n,&r,&p);
    vector<vector<int>>d(n,vector<int>(n)),a(n,vector<int>(p)),
        b(n,vector<int>(p));
    for(auto&row:d) {
        for(int&v:row) {
            scanf("%d",&v);
        }
    }
    for(int i=r;i<n;++i) {
        for(int&v:a[i]) {
            scanf("%d",&v);
        }
    }
    for(auto&row:b) {
        for(int&v:row) {
            scanf("%d",&v);
        }
    }
    int x,y;
    scanf("%d%d",&x,&y);
    --x;
    --y;
    vector<ll>inv(p+1);
    for(int i=1;i<=p;++i) {
        inv[i]=power(i,mod-2);
    }
    vector<vector<ll>>w(n,vector<ll>(n));
    for(int i=r;i<n;++i) {
        for(int j=0;j<n;++j) {
            if(i!=j) {
                w[i][j]=ew(a[i],b[j],d[i][j],inv);
            }
        }
    }
    vector<vector<ll>>L(n-r,vector<ll>(n-r));
    for(int i=r;i<n;++i) {
        ll sum=accumulate(w[i].begin(),w[i].end(),0LL)%mod;
        for(int j=r;j<n;++j) {
            L[i-r][j-r]=i==j?sum:(mod-w[i][j])%mod;
        }
        L[i-r][x-r]=w[i][y];
    }
    printf("%lld\n",det(L));
}

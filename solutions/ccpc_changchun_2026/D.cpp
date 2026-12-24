#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using i128=__int128_t;
ll egcd(ll a,ll b,ll&x,ll&y) {
    if(!b) {
        x=1;
        y=0;
        return a;
    }
    ll u,v;
    ll g=egcd(b,a%b,u,v);
    x=v;
    y=u-a/b*v;
    return g;
}
int main() {
    ll shift,a,b;
    scanf("%lld%lld%lld",&shift,&a,&b);
    a-=shift;
    b-=shift;
    ll iv,z,g=egcd(a,b,iv,z),mod=b/g;
    iv=(iv%mod+mod)%mod;
    int q1;
    scanf("%d",&q1);
    while(q1--) {
        ll tar;
        scanf("%lld",&tar);
        tar-=shift;
        int k=-1;
        ll ca=0,cb=0,sum=0;
        if(0<=tar && tar<=b) {
            for(int level=0;level<=60;++level) {
                i128 count=i128(1)<<level,N=count*tar;
                if(N%g) {
                    continue;
                }
                i128 p=(N/g%mod)*iv%mod,q=(N-a*p)/b;
                if(q>=0 && p+q<=count) {
                    k=level;
                    ca=p;
                    cb=q;
                    sum=count;
                    break;
                }
            }
        }
        (printf("%d\n",k),fflush(stdout));
        if(k<=0) {
            continue;
        }
        map<ll,ll>counts;
        counts[0]+=sum-ca-cb;
        counts[a]+=ca;
        counts[b]+=cb;
        vector<map<ll,pair<ll,ll>>>rec(k);
        for(int level=0;level<k;++level) {
            map<ll,ll>next;
            vector<ll>odd;
            for(auto [value,count]:counts) {
                if(count&1) {
                    odd.push_back(value);
                }
            }
            if(odd.size()==2) {
                ll u=odd[0],v=odd[1],take=min(counts[u],counts[v]),
                   mean=(u+v)/2;
                counts[u]-=take;
                counts[v]-=take;
                next[mean]+=take;
                rec[level][mean]={u,v};
            }
            for(auto [value,count]:counts) {
                if(count) {
                    next[value]+=count/2;
                    rec[level][value]={value,value};
                }
            }
            counts.swap(next);
        }
        for(int level=k-1;level>=0;--level) {
            auto [u,v]=rec[level].at(tar);
            (printf("%lld %lld\n",u+shift,v+shift),fflush(stdout));
            if(level) {
                if(!((scanf("%lld",&tar)==1)) || tar<0) {
                    return 0;
                }
                tar-=shift;
            }
        }
    }
}

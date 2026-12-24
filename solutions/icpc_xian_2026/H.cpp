#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using i128=__int128_t;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        ll x,y;
        scanf("%d%lld%lld",&n,&x,&y);
        vector<pair<ll,ll>>events;
        ll envelope=0;
        i128 cost=0;
        for(int i=0;i<n;++i) {
            ll a,b;
            scanf("%lld%lld",&a,&b);
            ll c=max(0LL,envelope-a);
            if(b>c) {
                cost+=(i128)(b-c)*y;
                events.push_back({c,-y});
                events.push_back({b,y});
            }
            envelope=max(envelope,a+b);
        }
        sort(events.begin(),events.end());
        i128 best=cost,slope=x;
        ll last=0;
        for(auto [at,delta]:events) {
            cost+=slope*(at-last);
            best=min(best,cost);
            slope+=delta;
            last=at;
        }
        printf("%lld\n",(ll)best);
    }
}

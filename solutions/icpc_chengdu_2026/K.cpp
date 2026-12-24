#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<ll>a(n),d(n);
        for(ll&x:a) {
            scanf("%lld",&x);
        }
        for(int i=1;i<n;++i) {
            scanf("%lld",&d[i]);
        }
        auto check=[&](ll e) {
            ll lo=a[0]-e,hi=a[0]+e;
            for(int i=1;i<n;++i) {
                ll L=a[i]-e,R=a[i]+e;
                ll le=min(R,hi-d[i]),rb=max(L,lo+d[i]);
                bool l=L<=le,r=rb<=R;
                if(!l && !r) {
                    return false;
                }
                lo=l?L:rb;
                hi=r?R:le;
            }
            return true;
        };
        ll lo=0,hi=1000000000;
        while(lo<hi) {
            ll mid=(lo+hi)/2;
            if(check(mid)) {
                hi=mid;
            }
            else {
                lo=mid+1;
            }
        }
        printf("%lld\n",lo);
    }
}

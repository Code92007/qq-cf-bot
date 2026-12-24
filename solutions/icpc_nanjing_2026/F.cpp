#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll rem(const array<ll,6>&a) {
    const ll score[]={1000,200,300,400,500,600};
    ll ans=100*(a[0]%3)+50*(a[4]%3);
    for(int i=0;i<6;++i) {
        ans+=a[i]/3*score[i];
    }
    return ans;
}
int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        array<ll,6>a;
        for(auto&v:a) {
            scanf("%lld",&v);
        }
        ll ans=0;
        for(int x=0;x<3;++x) {
            auto u=a;
            for(int i=0;i<5;++i) {
                u[i]-=x;
            }
            if(*min_element(u.begin(),u.end())<0) {
                continue;
            }
            ll P=u[0],Q=*min_element(u.begin()+1,u.end());
            for(int r=0;r<3;++r) {
                for(int s=0;s<3;++s) {
                    if(Q<r+s || P<s) {
                        continue;
                    }
                    ll B=(Q-r-s)/3,C=(P-s)/3,c=min(B,C),
                       b=B-c;
                    ll y=r+3*b,z=s+3*c;
                    auto v=u;
                    for(int i=0;i<6;++i) {
                        v[i]-=z+(i>0?y:0);
                    }
                    ans=max(ans,500LL*x+750*y+1500*z+rem(v));
                }
            }
        }
        printf("%lld\n",ans);
    }
}

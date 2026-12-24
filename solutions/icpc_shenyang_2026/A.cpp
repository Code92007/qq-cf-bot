#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

using int64=ll;

struct Factor {
    int64 p;
    int a;
    vector<int64>power;
    vector<int64>phi;
};

struct DivisorInfo {
    int64 val;
    int dc;
    int64 ways;
};

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int k;
        scanf("%d",&k);

        vector<Factor>factors(k);
        int td=1;

        for(auto&f:factors) {
            scanf("%lld%d",&f.p,&f.a);
            td*=f.a+1;

            f.power.assign(f.a+1,1);
            f.phi.assign(f.a+1,1);
            for(int e=1;e<=f.a;++e) {
                f.power[e]=f.power[e-1]*f.p;
                f.phi[e]=f.power[e-1]*(f.p-1);
            }
        }

        sort(factors.begin(),factors.end(),
             [](const Factor&a,const Factor&b) { return a.p<b.p;});

        vector<DivisorInfo>divisors;
        divisors.reserve(td);

        auto generate=[&](auto && self,int index,int64 val,int dc,
                           int64 ways) -> void {
            if(index==k) {
                divisors.push_back({val,dc,ways});
                return;
            }

            const Factor&f=factors[index];
            for(int b=0;b<=f.a;++b) {
                self(self,index+1,val*f.power[b],dc*(b+1),
                     ways*f.phi[f.a-b]);
            }
        };

        generate(generate,0,1,1,1);

        sort(divisors.begin(),divisors.end(),
             [](const DivisorInfo&a,const DivisorInfo&b) {
                 return a.val<b.val;
             });

        const int D=static_cast<int>(divisors.size());
        int64 ans=divisors[0].ways;

        for(const Factor&f:factors) {
            auto it=lower_bound(divisors.begin(),divisors.end(),f.p,
                                 [](const DivisorInfo&item,int64 val) {
                                     return item.val<val;
                                 });
            int step=static_cast<int>(it-divisors.begin());

            int64 cl=1;
            for(int pos=step,terms=2;pos<D;pos+=step,++terms) {
                const DivisorInfo&now=divisors[pos];
                cl=(cl/gcd(cl,now.val))*now.val;

                if(cl==now.val && now.dc==terms) {
                    ans+=now.ways;
                }
            }
        }

        printf("%lld\n",ans);
    }

    return 0;
}

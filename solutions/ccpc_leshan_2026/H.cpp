#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

int main() {

    string role;
    read(role);
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        ll val;
        scanf("%d%lld",&n,&val);
        vector<ll>a(n+1),sum(n+1);
        for(int i=1;i<=n;++i) {
            scanf("%lld",&a[i]);
            sum[i]=sum[i-1]+a[i];
        }
        vector<pair<int,int>>tar;
        for(int len=n;len>=1 && int(tar.size())<n;--len) {
            for(int l=1;l+len-1<=n && int(tar.size())<n;++l) {
                tar.emplace_back(l,l+len-1);
            }
        }
        vector<int>order(n),start(n);
        iota(order.begin(),order.end(),0);
        sort(order.begin(),order.end(),[&](int i,int j) {
            if(tar[i].second!=tar[j].second) {
                return tar[i].second<tar[j].second;
            }
            return tar[i].first<tar[j].first;
        });
        set<int>unused;
        for(int i=1;i<=n;++i) {
            unused.insert(i);
        }
        for(int i:order) {
            auto it=unused.lower_bound(tar[i].first);
            assert(it!=unused.end() && *it<=tar[i].second);
            start[i]=*it;
            unused.erase(it);
        }
        vector<ll>cost(n+1),gain(n+1);
        for(int i=0;i<n;++i) {
            auto [l,r]=tar[i];
            cost[i+1]=cost[i]+r-l;
            gain[i+1]=gain[i]+sum[r]-sum[l-1]-a[start[i]];
        }
        auto partial=[&](int i,ll steps) {
            auto [l,r]=tar[i];
            int p=start[i];
            ll l1=min<ll>(steps,p-l);
            return pair<int,int>{p-int(l1),p+int(steps-l1)};
        };
        auto val1=[&](ll m) {
            ll steps=m-n;
            int full=int(upper_bound(cost.begin(),cost.end(),steps)-
                          cost.begin())-
                      1;
            ll res=sum[n]+gain[full];
            if(full<n) {
                auto [l,r]=partial(full,steps-cost[full]);
                res+=sum[r]-sum[l-1]-a[start[full]];
            }
            return res;
        };
        if(role=="cat") {
            ll steps=val-n;
            int full=int(upper_bound(cost.begin(),cost.end(),steps)-
                          cost.begin())-
                      1;
            for(int i=0;i<n;++i) {
                pair<int,int>seg=i<full?tar[i]
                                    :i==full
                                        ?partial(i,steps-cost[i])
                                        :pair<int,int>{start[i],start[i]};
                printf("%d %d\n",seg.first,seg.second);
            }
        }
        else {
            ll lo=n,hi=n+cost[n];
            while(lo<hi) {
                ll mid=(lo+hi)/2;
                if(val1(mid)>=val) {
                    hi=mid;
                }
                else {
                    lo=mid+1;
                }
            }
            printf("%lld\n",lo);
        }
    }
    fflush(stdout);
}

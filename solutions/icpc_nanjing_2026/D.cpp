#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
struct State {
    ll sum,expiry;
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m;
        scanf("%d%d",&n,&m);
        vector<pair<ll,int>>items(n);
        for(auto&p:items) {
            scanf("%lld%d",&p.first,&p.second);
        }
        sort(items.begin(),items.end());
        vector<vector<State>>dp(m+1);
        dp[0].push_back({0,1});
        ll ans=0;
        for(auto [w,c]:items) {
            for(int cost=m;cost>=c;--cost) {
                auto&src=dp[cost-c];
                while(!src.empty() && src.back().expiry<w) {
                    src.pop_back();
                }
                if(src.empty()) {
                    continue;
                }
                State next{src.back().sum+w,src.back().sum+1};
                ans=max(ans,next.sum);
                auto&dst=dp[cost];
                while(!dst.empty() && dst.back().expiry<w) {
                    dst.pop_back();
                }
                if(!dst.empty() && dst.back().sum>=next.sum) {
                    continue;
                }
                while(!dst.empty() && dst.back().expiry<=next.expiry) {
                    dst.pop_back();
                }
                dst.push_back(next);
            }
        }
        printf("%lld\n",ans);
    }
}

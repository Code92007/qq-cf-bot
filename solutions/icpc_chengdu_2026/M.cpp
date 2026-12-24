#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        ll reach=numeric_limits<ll>::min(),largest=reach;
        int ans=0;
        while(n--) {
            ll l,r;
            scanf("%lld%lld",&l,&r);
            largest=max(largest,r);
            if(l>reach) {
                ++ans;
                reach=largest;
            }
        }
        printf("%d\n",ans);
    }
}

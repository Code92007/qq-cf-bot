#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);

        vector<pair<ll,ll>>stamps(n);
        ll M=0,A=0;

        for(auto&stamp:stamps) {
            scanf("%lld%lld",&stamp.first,&stamp.second);
            if(stamp.second>M) {
                M=stamp.second;
                A=stamp.first;
            }
        }

        bool ok=true;
        for(const auto&stamp:stamps) {
            ll a=stamp.first;
            ll m=stamp.second;
            if(M%m!=0 || A%m!=a%m) {
                ok=false;
                break;
            }
        }

        printf("%s\n",(ok?"YES":"NO"));
    }

    return 0;
}

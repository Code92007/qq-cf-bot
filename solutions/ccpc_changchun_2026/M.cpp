#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n,M;
    scanf("%d%d",&n,&M);
    vector<int>a(n),divisors(M+1);
    for(int&v:a) {
        scanf("%d",&v);
    }
    for(int d=2;d<=M;++d) {
        for(int v=d;v<=M;v+=d) {
            ++divisors[v];
        }
    }
    divisors[0]=M-1;
    ll ans=0;
    for(int c=0;c<n;++c) {
        for(int even=0;even<2;++even) {
            int g=0;
            for(int l=c-!even,r=c+1;l>=0 && r<n;--l,++r) {
                g=gcd(g,abs(a[l]-a[r]));
                if(g==1) {
                    break;
                }
                ans+=divisors[g];
            }
        }
    }
    printf("%lld\n",ans);
}

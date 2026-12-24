#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        ll a,b,ha,hb;
        scanf("%lld%lld%lld%lld",&a,&b,&ha,&hb);
        ll kill=(hb-1)/a+1,die=(ha-1)/b+1;
        printf("%s\n",(die>kill+3?"YES":"NO"));
    }
}

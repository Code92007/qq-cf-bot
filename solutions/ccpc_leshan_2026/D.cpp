#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        ll mx=-1;
        int first=0,last=0;
        for(int i=1;i<=n;++i) {
            ll x;
            scanf("%lld",&x);
            if(x>mx) {
                mx=x,first=last=i;
            }
            else if(x==mx) {
                last=i;
            }
        }
        printf("%d\n",(mx%2?last:first));
    }
}

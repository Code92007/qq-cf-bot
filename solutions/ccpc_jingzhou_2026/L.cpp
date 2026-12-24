#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {

    int T;
    scanf("%d",&T);

    while(T--) {
        ll X,B,D;
        scanf("%lld%lld%lld",&X,&B,&D);

        if(X<=B) {
            printf("%d\n",0);
            continue;
        }

        if(D>=B) {
            ll pieces=(X+B-1)/B;
            printf("%lld\n",pieces-1);
            continue;
        }

        ll p=1;
        while(2LL*p*B<X) {
            p*=2;
        }

        ll rem=X-p*B;
        ll extra=(rem+D-1)/D;
        ll pieces=min(2LL*p,p+extra);

        printf("%lld\n",pieces-1);
    }

    return 0;
}

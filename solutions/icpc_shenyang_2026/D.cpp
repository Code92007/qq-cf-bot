#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {

    int T;
    scanf("%d",&T);

    while(T--) {
        ll n,a,b,k;
        scanf("%lld%lld%lld%lld",&n,&a,&b,&k);

        if(a+b-1>n || (n>1 && a==1 && b==1)) {
            printf("%d\n",-1);
            continue;
        }

        if(n==1) {
            printf("%d\n",1);
            continue;
        }

        ll ans;

        if(b==1) {
            if(k==1) {
                ans=1;
            }
            else if(k<=a) {
                ans=n-a+k;
            }
            else {
                ans=n-k+2;
            }
        }
        else {
            ll s=a+b-1;
            if(k<=a) {
                ans=n-a+k;
            }
            else if(k<s) {
                ans=n-k+1;
            }
            else if(k==s) {
                ans=1;
            }
            else {
                ans=n-k+2;
            }
        }

        printf("%lld\n",ans);
    }

    return 0;
}

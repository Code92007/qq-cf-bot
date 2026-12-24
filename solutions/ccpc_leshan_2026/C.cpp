#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        ll n,k;
        scanf("%lld%lld",&n,&k);
        ll index=k==1?n-1:n/(k+1);
        printf("%s\n",(__builtin_popcountll(index)%2?"dog":"cat"));
    }
}

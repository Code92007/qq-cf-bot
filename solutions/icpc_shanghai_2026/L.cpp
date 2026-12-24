#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

ll l,r;

bool square(int x){
    int k=sqrt(x);
    return k*k==x;
}

void sol(){
    if(r<19){
        for(int x=l;x<r;x++){
            for(int y=x+1;y<=r;y++){
                if(square(x+y)&&square(x*y+1)){
                    printf("%d %d\n",x,y);
                    return;
                }
            }
        }
        puts("-1");
        return;
    }
    ll a=1,b=1e9;
    while(a<b){
        ll m=(a+b)/2;
        if(2*m*m-1>=l) b=m;
        else a=m+1;
    }
    ll n=2*a*a;
    printf("%lld %lld\n",n-1,n+1);
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%lld%lld",&l,&r);
        sol();
    }
    return 0;
}

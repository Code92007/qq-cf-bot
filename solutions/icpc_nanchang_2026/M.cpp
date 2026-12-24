#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int p,q;
ll n,a,b;

ll count(ll g,ll h){
    if(!q)return g;
    ll d=gcd(g,2ll);
    return (g+(h%d==0?d:0))/2;
}

void sol(){
    scanf("%lld%d%d",&n,&p,&q);
    ll g=n;
    a=b=0;
    for(int i=0;i<p;++i){
        ll x;
        scanf("%lld",&x);
        if(!i)a=x;
        g=gcd(g,x-a);
    }
    for(int i=0;i<q;++i){
        ll x;
        scanf("%lld",&x);
        if(!i)b=x;
        g=gcd(g,x-b);
    }
    ll all=count(gcd(g,a),b);
    ll even=p?count(gcd(g,2*a),b+a):g;
    printf("%lld\n",p || q?even-all:n);
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}

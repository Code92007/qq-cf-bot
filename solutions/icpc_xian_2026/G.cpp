#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Info {
    int mn;
    int mx;
    ll nf;
};

Info build(const vector<int>&a,int l,int r) {
    if(r-l==1) {
        return {a[l],a[l],0LL};
    }

    int mid=l+(r-l)/2;
    Info l1=build(a,l,mid);
    Info r1=build(a,mid,r);

    int mn=min(l1.mn,r1.mn);
    int mx=max(l1.mx,r1.mx);
    ll nf=max(static_cast<ll>(mx)-mn,l1.nf+r1.nf);
    return {mn,mx,nf};
}

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        int N=1<<n;
        vector<int>a(N);
        for(int&x:a) {
            scanf("%d",&x);
        }

        Info root=build(a,0,N);
        printf("%lld\n",max(static_cast<ll>(root.mx),root.nf));
    }
    return 0;
}

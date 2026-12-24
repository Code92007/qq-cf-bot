#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using Point=pair<ll,ll>;
vector<Point>frontier(vector<Point>a) {
    sort(a.begin(),a.end(),greater<Point>());
    vector<Point>b;
    ll best=-1;
    for(auto [p,d]:a) {
        if(d>best) {
            best=d;
            b.emplace_back(p,d);
        }
    }
    reverse(b.begin(),b.end());
    return b;
}
int main() {

    array<int,6>c;
    for(int&x:c) {
        if(!((scanf("%d",&x)==1))) {
            return 0;
        }
    }
    array<vector<Point>,6>slots;
    for(int i=0;i<6;++i) {
        slots[i].resize(c[i]);
        for(auto&[p,d]:slots[i]) {
            scanf("%lld%lld",&p,&d);
        }
    }
    auto enumerate=[&](int start) {
        vector<Point>a;
        a.reserve(c[start]*c[start+1]*c[start+2]);
        for(auto [p,d]:slots[start]) {
            for(auto [q,e]:slots[start+1]) {
                for(auto [r,f]:slots[start+2]) {
                    a.emplace_back(p+q+r,d+e+f);
                }
            }
        }
        return frontier(move(a));
    };
    auto a=enumerate(0),b=enumerate(3);
    reverse(b.begin(),b.end());
    ll ans=0;
    function<void(int,int,int,int)>solve=[&](int l,int r,int L,int R) {
        if(l>r) {
            return;
        }
        int mid=(l+r)/2,opt=L;
        ll best=-1;
        for(int j=L;j<=R;++j) {
            ll val=min(a[mid].first+b[j].first,100000000LL)*
                    (a[mid].second+b[j].second);
            if(val>best) {
                best=val,opt=j;
            }
        }
        ans=max(ans,best);
        solve(l,mid-1,L,opt);
        solve(mid+1,r,opt,R);
    };
    solve(0,int(a.size())-1,0,int(b.size())-1);
    printf("%.15Lf\n",1.0L+ans/10000000000000000.0L);
}

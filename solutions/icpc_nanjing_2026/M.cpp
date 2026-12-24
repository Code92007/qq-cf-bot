#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using i128=__int128_t;
struct Point {
    ll x,y;
};
struct Event {
    i128 num;
    ll den;
    int delta;
};
bool lf(const Event&a,const Event&b) {
    return a.num*b.den<b.num*a.den;
}
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<Point>p(n);
        for(auto&v:p) {
            scanf("%lld%lld",&v.x,&v.y);
        }
        vector<Event>ev;
        ev.reserve(3*n);
        for(int i=0;i<n;++i) {
            auto a=p[i],b=p[(i+1)%n];
            ll dx=b.x-a.x,dy=b.y-a.y;
            ll den=dx*dx+dy*dy,proj=-(a.x*dx+a.y*dy),
               aa=a.x*a.x+a.y*a.y,bb=b.x*b.x+b.y*b.y;
            if(0<proj && proj<den) {
                i128 cross=i128(a.x)*b.y-i128(a.y)*b.x;
                ev.push_back({cross*cross,den,2});
                ev.push_back({aa,1,-1});
                ev.push_back({bb,1,-1});
            }
            else {
                ev.push_back({min(aa,bb),1,1});
                ev.push_back({max(aa,bb),1,-1});
            }
        }
        sort(ev.begin(),ev.end(),lf);
        int cur=0,ans=0;
        for(int i=0;i<(int)ev.size();) {
            int j=i;
            while(j<(int)ev.size() && !lf(ev[i],ev[j])) {
                cur+=ev[j++].delta;
            }
            ans=max(ans,cur);
            i=j;
        }
        printf("%d\n",ans);
    }
}

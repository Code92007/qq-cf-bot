#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using Dir=pair<ll,ll>;
__int128 cross(Dir a,Dir b) {
    return (__int128)a.first*b.second-(__int128)a.second*b.first;
}
int half(Dir a) {
    return a.second>0 || (a.second==0 && a.first>0)?0:1;
}
struct AngleLess {
    bool operator()(Dir a,Dir b) const {
        if(half(a)!=half(b)) {
            return half(a)<half(b);
        }
        return cross(a,b)>0;
    }
};
struct Window {
    map<Dir,int,AngleLess>count;
    int bad=0;
    static int gap(Dir a,Dir b) {
        return a==b || cross(a,b)<0;
    }
    void add(Dir d) {
        auto it=count.find(d);
        if(it!=count.end()) {
            ++it->second;
            return;
        }
        if(count.empty()) {
            count[d]=1;
            bad=1;
            return;
        }
        auto r=count.lower_bound(d);
        if(r==count.end()) {
            r=count.begin();
        }
        auto l=r==count.begin()?prev(count.end()):prev(r);
        bad-=gap(l->first,r->first);
        bad+=gap(l->first,d)+gap(d,r->first);
        count[d]=1;
    }
    void remove(Dir d) {
        auto it=count.find(d);
        if(--it->second) {
            return;
        }
        if(count.size()==1) {
            count.clear();
            bad=0;
            return;
        }
        auto r=next(it);
        if(r==count.end()) {
            r=count.begin();
        }
        auto l=it==count.begin()?prev(count.end()):prev(it);
        bad-=gap(l->first,d)+gap(d,r->first);
        bad+=gap(l->first,r->first);
        count.erase(it);
    }
    bool valid() const {
        return count.size()>=3 && bad==0;
    }
};
int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<Dir>a(n);
        for(auto&[x,y]:a) {
            scanf("%lld%lld",&x,&y);
            ll g=gcd(llabs(x),llabs(y));
            x/=g;
            y/=g;
        }
        Window w;
        int l=0,ans=n+1;
        for(int r=0;r<n;++r) {
            w.add(a[r]);
            while(w.valid()) {
                ans=min(ans,r-l+1);
                w.remove(a[l++]);
            }
        }
        printf("%d\n",(ans==n+1?-1:ans));
    }
}

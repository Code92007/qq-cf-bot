#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using i128=__int128_t;
struct P {
    ll x,y;
    int id;
};
i128 cross(P a,P b,P c) {
    return (i128)(b.x-a.x)*(c.y-a.y)-(i128)(b.y-a.y)*(c.x-a.x);
}
bool triangle(P a,P b,P c,P q) {
    i128 x=cross(a,b,q),y=cross(b,c,q),z=cross(c,a,q);
    return (x>0 && y>0 && z>0) || (x<0 && y<0 && z<0);
}
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,q;
        scanf("%d%d",&n,&q);
        vector<P>p(n);
        for(int i=0;i<n;++i) {
            scanf("%lld%lld",&p[i].x,&p[i].y);
            p[i].id=i+1;
        }
        vector<P>sorted=p;
        sort(sorted.begin(),sorted.end(),
             [](P a,P b) { return a.x!=b.x?a.x<b.x:a.y<b.y;});
        vector<P>h;
        for(P a:sorted) {
            while(h.size()>=2 && cross(h[h.size()-2],h.back(),a)<=0) {
                h.pop_back();
            }
            h.push_back(a);
        }
        int lower=h.size();
        for(int i=n-2;i>=0;--i) {
            P a=sorted[i];
            while((int)h.size()>lower &&
                  cross(h[h.size()-2],h.back(),a)<=0) {
                h.pop_back();
            }
            h.push_back(a);
        }
        h.pop_back();
        int H=h.size(),witness=-1;
        if(H==4) {
            for(int i=0;i<n;++i) {
                if(cross(h[0],h[2],p[i])!=0 &&
                   cross(h[1],h[3],p[i])!=0) {
                    witness=i;
                    break;
                }
            }
        }
        while(q--) {
            P a;
            scanf("%lld%lld",&a.x,&a.y);
            if(H<3 || cross(h[0],h[1],a)<=0 ||
               cross(h[0],h[H-1],a)>=0) {
                printf("%d\n",-1);
                continue;
            }
            int lo=1,hi=H-1;
            while(hi-lo>1) {
                int mid=(lo+hi)/2;
                if(cross(h[0],h[mid],a)>=0) {
                    lo=mid;
                }
                else {
                    hi=mid;
                }
            }
            if(cross(h[lo],h[lo+1],a)<=0) {
                printf("%d\n",-1);
                continue;
            }
            if(cross(h[0],h[lo],a)>0) {
                printf("%d\n%d %d %d\n",3,h[0].id,h[lo].id,h[lo+1].id);
                continue;
            }
            vector<P>v{h[0],h[lo-1],h[lo],h[lo+1]};
            if(H==4) {
                if(witness>=0) {
                    v.push_back(p[witness]);
                }
            }
            else {
                for(P b:h) {
                    bool used=false;
                    for(P c:v) {
                        if(b.id==c.id) {
                            used=true;
                        }
                    }
                    if(!used) {
                        v.push_back(b);
                        break;
                    }
                }
            }
            bool found=false;
            for(int i=0;i<(int)v.size() && !found;++i) {
                for(int j=i+1;j<(int)v.size() && !found;++j) {
                    for(int k=j+1;k<(int)v.size();++k) {
                        if(triangle(v[i],v[j],v[k],a)) {
                            printf("%d\n%d %d %d\n",3,v[i].id,v[j].id,
                                   v[k].id);
                            found=true;
                            break;
                        }
                    }
                }
            }
            if(!found) {
                printf("%d\n%d %d %d %d\n",4,v[0].id,v[1].id,v[2].id,
                       v[3].id);
            }
        }
    }
}

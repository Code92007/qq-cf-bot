#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

using int64=ll;
using i128=__int128_t;

struct Point {
    int64 x,y;
};

struct PolarVector {
    int64 x,y;
    int id;
};

static i128 cross(int64 ax,int64 ay,int64 bx,int64 by) {
    return (i128)ax*by-(i128)ay*bx;
}

static vector<int>cob(const vector<Point>&points,const vector<int>&side,
                       const Point&origin) {
    int n=(int)points.size();
    vector<PolarVector>vectors;
    vectors.reserve(n);

    for(int i=0;i<n;++i) {
        int64 dx=points[i].x-origin.x;
        int64 dy=points[i].y-origin.y;
        if(side[i]==-1) {
            dx=-dx;
            dy=-dy;
        }
        vectors.push_back({dx,dy,i});
    }

    // All reflected vectors lie in the same open half-plane.
    sort(vectors.begin(),vectors.end(),
         [](const PolarVector&a,const PolarVector&b) {
             return cross(a.x,a.y,b.x,b.y)>0;
         });

    vector<int>before(n);
    int sp=0;
    int sn=0;

    for(const auto&v:vectors) {
        if(side[v.id]==1) {
            before[v.id]=sn;
            ++sp;
        }
        else {
            before[v.id]=sp;
            ++sn;
        }
    }

    return before;
}

int main() {

    int T;
    scanf("%d",&T);

    while(T--) {
        int n;
        scanf("%d",&n);

        Point P,Q;
        scanf("%lld%lld",&P.x,&P.y);
        scanf("%lld%lld",&Q.x,&Q.y);

        int64 dx=Q.x-P.x;
        int64 dy=Q.y-P.y;

        vector<Point>points(n);
        vector<int>side(n);
        int pc=0;

        for(int i=0;i<n;++i) {
            scanf("%lld%lld",&points[i].x,&points[i].y);
            i128 val=cross(dx,dy,points[i].x-P.x,points[i].y-P.y);
            side[i]=(val>0?1:-1);
            if(side[i]==1) {
                ++pc;
            }
        }

        vector<int>bp=cob(points,side,P);
        vector<int>bq=cob(points,side,Q);

        int64 ans=0;
        for(int i=0;i<n;++i) {
            int64 deg;
            int64 oc;

            if(side[i]==1) {
                deg=(int64)bq[i]-bp[i];
                oc=n-pc;
            }
            else {
                deg=(int64)bp[i]-bq[i];
                oc=pc;
            }

            ans+=deg*(oc-deg);
        }

        printf("%lld\n",ans);
    }

    return 0;
}

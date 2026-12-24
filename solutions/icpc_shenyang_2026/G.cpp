#include<bits/stdc++.h>
using namespace std;

using int64=long long;
using i128=__int128_t;

struct Point {
    int x,y;
};

struct Ray {
    int x,y;
};

// The open half-plane is dx * y - dy * x > c.
// cut is the number of input points strictly to the right.
struct Line {
    int dx,dy,c,cut;
};

static int half(int x,int y) {
    return (y>0 || (y==0 && x>0))?0:1;
}

static int64 cr1(const Ray&a,const Ray&b) {
    return 1LL*a.x*b.y-1LL*a.y*b.x;
}

static int64 cl(const Line&a,const Line&b) {
    return 1LL*a.dx*b.dy-1LL*a.dy*b.dx;
}

static bool sd(const Line&a,const Line&b) {
    return cl(a,b)==0 && 1LL*a.dx*b.dx+1LL*a.dy*b.dy>0;
}

static bool ll(const Line&a,const Line&b) {
    int ha=half(a.dx,a.dy);
    int hb=half(b.dx,b.dy);
    if(ha!=hb) {
        return ha<hb;
    }

    int64 cr=cl(a,b);
    if(cr!=0) {
        return cr>0;
    }

    // Same direction: put the stronger constraint first.
    int sa=a.dx!=0?abs(a.dx):abs(a.dy);
    int sb=b.dx!=0?abs(b.dx):abs(b.dy);
    int64 lhs=1LL*a.c*sb;
    int64 rhs=1LL*b.c*sa;
    if(lhs!=rhs) {
        return lhs>rhs;
    }
    return a.cut<b.cut;
}

// Whether the intersection of a and b is strictly inside h.
// The caller guarantees that a and b are not parallel.
static bool ii(const Line&h,const Line&a,const Line&b) {
    int64 D=cl(a,b);
    int64 X=1LL*a.c*b.dx-1LL*a.dx*b.c;
    int64 Y=1LL*a.c*b.dy-1LL*a.dy*b.c;
    i128 val=(i128)h.dx*Y-(i128)h.dy*X-(i128)h.c*D;
    return D>0?val>0:val<0;
}

static bool feasible(const vector<Line>&lines,int k,vector<int>&que) {
    int head=0,tail=0;
    int ld=-1;

    for(int id=0;id<(int)lines.size();++id) {
        const Line&cur=lines[id];
        if(cur.cut>=k) {
            continue;
        }

        // The first active line in a parallel group is the strongest.
        if(ld!=-1 && sd(lines[ld],cur)) {
            continue;
        }
        ld=id;

        while(tail-head>=2 &&
              !ii(cur,lines[que[tail-2]],lines[que[tail-1]])) {
            --tail;
        }
        while(tail-head>=2 &&
              !ii(cur,lines[que[head]],lines[que[head+1]])) {
            ++head;
        }

        // Same-direction lines have already been removed.
        // With the bounding box, adjacent opposite directions
        // cannot occur for a feasible bounded open intersection.
        if(tail>head && cl(lines[que[tail-1]],cur)==0) {
            return false;
        }
        que[tail++]=id;
    }

    while(tail-head>=3 &&
          !ii(lines[que[head]],lines[que[tail-2]],lines[que[tail-1]])) {
        --tail;
    }
    while(tail-head>=3 &&
          !ii(lines[que[tail-1]],lines[que[head]],lines[que[head+1]])) {
        ++head;
    }

    if(tail-head<3) {
        return false;
    }

    // A bounded polygon with nonempty interior has every
    // consecutive direction gap strictly between 0 and pi.
    for(int pos=head;pos<tail;++pos) {
        int nxt=(pos+1==tail?head:pos+1);
        if(cl(lines[que[pos]],lines[que[nxt]])<=0) {
            return false;
        }
    }
    return true;
}

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<Point>p(n);
        for(auto&pt:p) {
            scanf("%d%d",&pt.x,&pt.y);
        }

        int upper=(n-1)/2;
        if(upper==1) {
            printf("%d\n",1);
            continue;
        }

        vector<Line>lines;
        lines.reserve((size_t)n*(n-1)/2+4);
        vector<Ray>rays;
        rays.reserve(n-1);

        for(int i=0;i<n;++i) {
            rays.clear();
            for(int j=0;j<n;++j) {
                if(i==j) {
                    continue;
                }
                rays.push_back({p[j].x-p[i].x,p[j].y-p[i].y});
            }

            sort(rays.begin(),rays.end(),[](const Ray&a,const Ray&b) {
                int ha=half(a.x,a.y);
                int hb=half(b.x,b.y);
                if(ha!=hb) {
                    return ha<hb;
                }
                return cr1(a,b)>0;
            });

            int m=(int)rays.size();
            int re=1;
            for(int a=0;a<m;++a) {
                re=max(re,a+1);
                while(re<a+m && cr1(rays[a],rays[re%m])>0) {
                    ++re;
                }

                int lc=re-a-1;
                int rc=n-2-lc;
                if(rc<upper) {
                    int dx=rays[a].x;
                    int dy=rays[a].y;
                    int64 c=1LL*dx*p[i].y-1LL*dy*p[i].x;
                    lines.push_back({dx,dy,(int)c,rc});
                }
            }
        }

        constexpr int B=10001;
        lines.push_back({1,0,-B,0});
        lines.push_back({0,1,-B,0});
        lines.push_back({-1,0,-B,0});
        lines.push_back({0,-1,-B,0});

        sort(lines.begin(),lines.end(),ll);
        vector<int>que(lines.size());

        int lo=1,hi=upper;
        while(lo<hi) {
            int mid=(lo+hi+1)/2;
            if(feasible(lines,mid,que)) {
                lo=mid;
            }
            else {
                hi=mid-1;
            }
        }
        printf("%d\n",lo);
    }
    return 0;
}

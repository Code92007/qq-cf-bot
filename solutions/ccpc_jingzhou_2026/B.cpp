#include<bits/stdc++.h>
using namespace std;

constexpr int INF=1000000000;

struct Night {
    int a,b,c,d;
};

class MinSegmentTree {
  private:
    int size;
    vector<int>tree;

    void pu(int p) {
        for(p>>=1;p>0;p>>=1) {
            tree[p]=min(tree[p<<1],tree[p<<1|1]);
        }
    }

  public:
    explicit MinSegmentTree(const vector<int>&initial) {
        size=1;
        while(size<static_cast<int>(initial.size())) {
            size<<=1;
        }
        tree.assign(size<<1,INF);
        for(int i=0;i<static_cast<int>(initial.size());++i) {
            tree[size+i]=initial[i];
        }
        for(int p=size-1;p>=1;--p) {
            tree[p]=min(tree[p<<1],tree[p<<1|1]);
        }
    }

    int mn() const {
        return tree[1];
    }

    void sp(int pos,int val) {
        int p=size+pos;
        tree[p]=val;
        pu(p);
    }

    void ap(int pos,int delta) {
        int p=size+pos;
        tree[p]+=delta;
        pu(p);
    }
};

int main() {

    int n,m;
    if(!((scanf("%d%d",&n,&m)==2))) {
        return 0;
    }

    vector<Night>nights(m);
    vector<int>initial(n,0);

    for(Night&e:nights) {
        scanf("%d%d%d%d",&e.a,&e.b,&e.c,&e.d);
        --e.a;
        --e.b;
        --e.d;
        initial[e.d]=INF;
    }

    MinSegmentTree seg(initial);
    int offset=0;

    for(int i=m-1;i>=0;--i) {
        const Night&e=nights[i];

        // Undo the death: the dying demon may choose the best successor.
        int best=seg.mn();
        seg.sp(e.d,best);

        // Add this night's observation cost.
        offset+=e.c;
        int delta=1-2*e.c;
        seg.ap(e.a,delta);
        seg.ap(e.b,delta);
    }

    printf("%d\n",offset+seg.mn());
    return 0;
}

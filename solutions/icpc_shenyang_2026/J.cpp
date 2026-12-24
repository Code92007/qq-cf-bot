#include<bits/stdc++.h>
using namespace std;

using u64=uint64_t;

static inline bool com(u64 x,u64 y) {
    u64 z=x&y;
    return z==x || z==y;
}

struct Query {
    int l1;
    int next;
};

int main() {

    int n,m,q;
    scanf("%d%d%d",&n,&m,&q);

    vector<u64>a(n+1);
    for(int i=1;i<=n;++i) {
        scanf("%llu",&a[i]);
    }

    vector<int>head(n+1,-1);
    vector<Query>q1(q);
    for(int id=0;id<q;++id) {
        int l,r;
        scanf("%d%d",&l,&r);
        q1[id]={l,head[r]};
        head[r]=id;
    }

    vector<int>lb(n+1,0);
    vector<int>active;
    active.reserve(m+1);

    // Reverse sweep: find the nearest incomparable position on the left.
    for(int i=n;i>=1;--i) {
        int kept=0;
        int os=static_cast<int>(active.size());
        for(int k=0;k<os;++k) {
            int j=active[k];
            if(com(a[i],a[j])) {
                active[kept++]=j;
            }
            else {
                lb[j]=i;
            }
        }
        active.resize(kept);
        active.push_back(i);
    }

    active.clear();
    vector<int>ans(q,0);

    // Forward sweep: maintain positions comparable with their whole suffix.
    for(int r=1;r<=n;++r) {
        int kept=0;
        int os=static_cast<int>(active.size());
        for(int k=0;k<os;++k) {
            int i=active[k];
            if(com(a[i],a[r])) {
                active[kept++]=i;
            }
        }
        active.resize(kept);
        active.push_back(r);

        for(int id=head[r];id!=-1;id=q1[id].next) {
            int l=q1[id].l1;
            int count=0;
            for(int i:active) {
                if(lb[i]<l && l<=i) {
                    ++count;
                }
            }
            ans[id]=count;
        }
    }

    for(int res:ans) {
        printf("%d\n",res);
    }
    return 0;
}

#include<bits/stdc++.h>
using namespace std;

class SegmentTree {
    int n;
    vector<int>sum;
    vector<unsigned char>lazy;

    void build(int node,int l,int r,const vector<unsigned char>&initial) {
        if(l==r) {
            sum[node]=initial[l];
            return;
        }
        int mid=(l+r)>>1;
        build(node<<1,l,mid,initial);
        build(node<<1|1,mid+1,r,initial);
        sum[node]=sum[node<<1]+sum[node<<1|1];
    }

    void af(int node,int l,int r) {
        sum[node]=r-l+1-sum[node];
        lazy[node]^=1;
    }

    void pd(int node,int l,int r) {
        if(!lazy[node] || l==r) {
            return;
        }
        int mid=(l+r)>>1;
        af(node<<1,l,mid);
        af(node<<1|1,mid+1,r);
        lazy[node]=0;
    }

    void flip(int node,int l,int r,int ql,int qr) {
        if(ql<=l && r<=qr) {
            af(node,l,r);
            return;
        }
        pd(node,l,r);
        int mid=(l+r)>>1;
        if(ql<=mid) {
            flip(node<<1,l,mid,ql,qr);
        }
        if(qr>mid) {
            flip(node<<1|1,mid+1,r,ql,qr);
        }
        sum[node]=sum[node<<1]+sum[node<<1|1];
    }

    int query(int node,int l,int r,int ql,int qr) {
        if(ql<=l && r<=qr) {
            return sum[node];
        }
        pd(node,l,r);
        int mid=(l+r)>>1;
        int res=0;
        if(ql<=mid) {
            res+=query(node<<1,l,mid,ql,qr);
        }
        if(qr>mid) {
            res+=query(node<<1|1,mid+1,r,ql,qr);
        }
        return res;
    }

  public:
    SegmentTree(int size,const vector<unsigned char>&initial)
        :n(size),sum(4*size+8,0),lazy(4*size+8,0) {
        build(1,1,n,initial);
    }

    void fr(int l,int r) {
        flip(1,1,n,l,r);
    }

    int rs(int l,int r) {
        return query(1,1,n,l,r);
    }

    int pv(int p1) {
        return query(1,1,n,p1,p1);
    }
};

struct Query {
    int l,r,next;
};

int main() {
        int n,q;
    if(!(scanf("%d",&n)==1)) {
        return 0;
    }
    scanf("%d",&q);

    vector<int>a(n+1),pos(n+1);
    for(int i=1;i<=n;++i) {
        scanf("%d",&a[i]);
        pos[a[i]]=i;
    }

    vector<int>head(n+1,-1);
    vector<Query>q1(q);
    vector<int>ans(q);
    for(int id=0;id<q;++id) {
        int k,l,r;
        scanf("%d",&k);
        scanf("%d",&l);
        scanf("%d",&r);
        q1[id]={l,r,head[k]};
        head[k]=id;
    }

    // Direct simulation for starting label 1.
    vector<unsigned char>initial(n+2,0);
    for(int val=1;val<=n;++val) {
        int p=pos[val];
        if(!initial[p-1] && !initial[p+1]) {
            initial[p]=1;
        }
    }
    SegmentTree tree(n,initial);

    // Edge i joins positions i and i+1.
    set<int>up,down;
    up.insert(0);
    for(int i=1;i<n;++i) {
        if(a[i]<a[i+1]) {
            up.insert(up.end(),i);
        }
        else {
            down.insert(down.end(),i);
        }
    }
    down.insert(down.end(),n);

    for(int k=1;k<=n;++k) {
        for(int id=head[k];id!=-1;id=q1[id].next) {
            ans[id]=tree.rs(q1[id].l,q1[id].r);
        }
        if(k==n) {
            break;
        }

        int p=pos[k];

        int r1=*down.lower_bound(p);
        auto it=up.lower_bound(p);
        --it;
        int l1=*it+1;

        // Both endpoint checks use the current, unmodified state.
        if(l1>1 && tree.pv(l1-1)) {
            ++l1;
        }
        if(r1<n && tree.pv(r1+1)) {
            --r1;
        }

        // A singleton interval means p is reactivated at the end.
        if(l1<r1) {
            tree.fr(l1,r1);
        }

        // p moves from the earliest position to the latest position.
        if(p>1) {
            down.erase(p-1);
            up.insert(p-1);
        }
        if(p<n) {
            up.erase(p);
            down.insert(p);
        }
    }

        for(int id=0;id<q;++id) {
        printf("%d\n",ans[id]);
    }
    return 0;
}

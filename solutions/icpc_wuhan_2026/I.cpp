#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

class LinkCutTree {
    struct Node {
        int ch[2]={0,0};
        int fa=0;
        bool rev=false;
    };

    vector<Node>tr;
    vector<int>stk;

    bool iar(int x) const {
        int f=tr[x].fa;
        return tr[f].ch[0]!=x && tr[f].ch[1]!=x;
    }

    void ar(int x) {
        if(x==0) {
            return;
        }
        swap(tr[x].ch[0],tr[x].ch[1]);
        tr[x].rev=!tr[x].rev;
    }

    void pd(int x) {
        if(!tr[x].rev) {
            return;
        }
        ar(tr[x].ch[0]);
        ar(tr[x].ch[1]);
        tr[x].rev=false;
    }

    void rotate(int x) {
        int y=tr[x].fa;
        int z=tr[y].fa;
        int d=(tr[y].ch[1]==x);
        int b=tr[x].ch[d^1];

        if(!iar(y)) {
            tr[z].ch[tr[z].ch[1]==y]=x;
        }
        tr[x].fa=z;

        tr[x].ch[d^1]=y;
        tr[y].fa=x;

        tr[y].ch[d]=b;
        if(b!=0) {
            tr[b].fa=y;
        }
    }

    void splay(int x) {
        int top=0;
        int y=x;
        stk[++top]=y;
        while(!iar(y)) {
            y=tr[y].fa;
            stk[++top]=y;
        }
        while(top>0) {
            pd(stk[top--]);
        }

        while(!iar(x)) {
            int p=tr[x].fa;
            int g=tr[p].fa;
            if(!iar(p)) {
                bool same=((tr[p].ch[1]==x)==(tr[g].ch[1]==p));
                if(same) {
                    rotate(p);
                }
                else {
                    rotate(x);
                }
            }
            rotate(x);
        }
    }

    void access(int x) {
        int last=0;
        for(int y=x;y!=0;y=tr[y].fa) {
            splay(y);
            tr[y].ch[1]=last;
            if(last!=0) {
                tr[last].fa=y;
            }
            last=y;
        }
        splay(x);
    }

    void mr(int x) {
        access(x);
        ar(x);
    }

    int fr(int x) {
        access(x);
        while(true) {
            pd(x);
            if(tr[x].ch[0]==0) {
                break;
            }
            x=tr[x].ch[0];
        }
        splay(x);
        return x;
    }

  public:
    explicit LinkCutTree(int n):tr(n+1),stk(n+1) {
    }

    bool connected(int x,int y) {
        if(x==y) {
            return true;
        }
        mr(x);
        return fr(y)==x;
    }

    // The two vertices must belong to different represented trees.
    void link(int x,int y) {
        mr(x);
        tr[x].fa=y;
    }

    // (x, y) is an existing edge of the represented forest.
    void cut(int x,int y) {
        mr(x);
        access(y);
        if(tr[y].ch[0]==x && tr[x].ch[1]==0) {
            tr[y].ch[0]=0;
            tr[x].fa=0;
        }
    }
};

struct Info {
    int mn;
    int cnt;
};

class SegmentTree {
    int n;
    vector<int>mn,cnt,lazy;

    static Info mi(const Info&a,const Info&b) {
        if(a.mn<b.mn) {
            return a;
        }
        if(a.mn>b.mn) {
            return b;
        }
        return {a.mn,a.cnt+b.cnt};
    }

    void build(int p,int l,int r) {
        mn[p]=0;
        lazy[p]=0;
        cnt[p]=r-l+1;
        if(l==r) {
            return;
        }
        int mid=(l+r)>>1;
        build(p<<1,l,mid);
        build(p<<1|1,mid+1,r);
    }

    void apply(int p,int delta) {
        mn[p]+=delta;
        lazy[p]+=delta;
    }

    void pd(int p) {
        if(lazy[p]==0) {
            return;
        }
        apply(p<<1,lazy[p]);
        apply(p<<1|1,lazy[p]);
        lazy[p]=0;
    }

    void pull(int p) {
        mn[p]=min(mn[p<<1],mn[p<<1|1]);
        cnt[p]=0;
        if(mn[p<<1]==mn[p]) {
            cnt[p]+=cnt[p<<1];
        }
        if(mn[p<<1|1]==mn[p]) {
            cnt[p]+=cnt[p<<1|1];
        }
    }

    void add(int p,int l,int r,int ql,int qr,int delta) {
        if(ql<=l && r<=qr) {
            apply(p,delta);
            return;
        }
        pd(p);
        int mid=(l+r)>>1;
        if(ql<=mid) {
            add(p<<1,l,mid,ql,qr,delta);
        }
        if(qr>mid) {
            add(p<<1|1,mid+1,r,ql,qr,delta);
        }
        pull(p);
    }

    Info query(int p,int l,int r,int ql,int qr) {
        if(ql<=l && r<=qr) {
            return {mn[p],cnt[p]};
        }
        pd(p);
        int mid=(l+r)>>1;
        if(qr<=mid) {
            return query(p<<1,l,mid,ql,qr);
        }
        if(ql>mid) {
            return query(p<<1|1,mid+1,r,ql,qr);
        }
        return mi(query(p<<1,l,mid,ql,qr),
                  query(p<<1|1,mid+1,r,ql,qr));
    }

  public:
    explicit SegmentTree(int n)
        :n(n),mn(4*n+4),cnt(4*n+4),lazy(4*n+4) {
        build(1,1,n);
    }

    void add(int l,int r,int delta) {
        if(l<=r) {
            add(1,1,n,l,r,delta);
        }
    }

    Info query(int l,int r) {
        return query(1,1,n,l,r);
    }
};

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m;
        scanf("%d%d",&n,&m);

        vector<int>u(m+1),v(m+1);
        for(int i=1;i<=m;++i) {
            scanf("%d%d",&u[i],&v[i]);
        }

        LinkCutTree lct(n);
        SegmentTree seg(m);
        vector<int>deg(n+1,0);
        vector<int>last(n+1,0);

        int l1=1;
        ll ans=0;

        for(int r=1;r<=m;++r) {
            int x=u[r];
            int y=v[r];

            while(deg[x]>=2 || deg[y]>=2 || lct.connected(x,y)) {
                int a=u[l1];
                int b=v[l1];
                lct.cut(a,b);
                --deg[a];
                --deg[b];
                ++l1;
            }

            lct.link(x,y);
            ++deg[x];
            ++deg[y];

            seg.add(1,r,-1);
            seg.add(last[x]+1,r,1);
            seg.add(last[y]+1,r,1);
            last[x]=last[y]=r;

            Info res=seg.query(l1,r);
            // On this range the minimum is always exactly one.
            ans+=res.cnt;
        }

        printf("%lld\n",ans);
    }
    return 0;
}

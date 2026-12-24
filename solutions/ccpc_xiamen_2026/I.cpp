#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

class SegmentTree {
    int n;
    vector<int>mn,cnt0,cnt1,lazy;

    void build(int p,int l,int r) {
        cnt0[p]=r-l+1;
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

    void push(int p) {
        if(lazy[p]!=0) {
            apply(p<<1,lazy[p]);
            apply(p<<1|1,lazy[p]);
            lazy[p]=0;
        }
    }

    void pull(int p) {
        int x=p<<1,y=x|1;
        int m=min(mn[x],mn[y]);
        mn[p]=m;
        cnt0[p]=cnt1[p]=0;
        if(mn[x]==m) {
            cnt0[p]+=cnt0[x];
            cnt1[p]+=cnt1[x];
        }
        else if(mn[x]==m+1) {
            cnt1[p]+=cnt0[x];
        }
        if(mn[y]==m) {
            cnt0[p]+=cnt0[y];
            cnt1[p]+=cnt1[y];
        }
        else if(mn[y]==m+1) {
            cnt1[p]+=cnt0[y];
        }
    }

    void ai(int p,int l,int r,int ql,int qr,int delta) {
        if(ql<=l && r<=qr) {
            apply(p,delta);
            return;
        }
        push(p);
        int mid=(l+r)>>1;
        if(ql<=mid) {
            ai(p<<1,l,mid,ql,qr,delta);
        }
        if(qr>mid) {
            ai(p<<1|1,mid+1,r,ql,qr,delta);
        }
        pull(p);
    }

  public:
    explicit SegmentTree(int n_)
        :n(n_),mn(4*n_+8,0),cnt0(4*n_+8,0),cnt1(4*n_+8,0),
          lazy(4*n_+8,0) {
        build(1,1,n);
    }

    void add(int l,int r,int delta) {
        l=max(l,1);
        r=min(r,n);
        if(l<=r) {
            ai(1,1,n,l,r,delta);
        }
    }

    int co() const {
        if(mn[1]==0) {
            return cnt1[1];
        }
        if(mn[1]==1) {
            return cnt0[1];
        }
        return 0;
    }
};

struct SAMState {
    array<int,26>next{};
    int link=0;
    int len=0;
};

struct Block {
    int r1=0;
    int a=0,b=0,c=0;
    int next=0;
};

int main() {

    string s;
    if(!((read(s)))) {
        return 0;
    }
    int n=(int)s.size();
    vector<int>ps(n+1);
    vector<int>fa,len1;
    int sum=1;

    // State 1 is the root; state 0 is the null state.
    {
        vector<SAMState>sam(2*n+5);
        int last=1;
        for(int i=1;i<=n;++i) {
            int ch=s[i-1]-'a';
            int cur=++sum;
            sam[cur].len=sam[last].len+1;
            int p=last;
            while(p && sam[p].next[ch]==0) {
                sam[p].next[ch]=cur;
                p=sam[p].link;
            }
            if(p==0) {
                sam[cur].link=1;
            }
            else {
                int q=sam[p].next[ch];
                if(sam[p].len+1==sam[q].len) {
                    sam[cur].link=q;
                }
                else {
                    int clone=++sum;
                    sam[clone]=sam[q];
                    sam[clone].len=sam[p].len+1;
                    while(p && sam[p].next[ch]==q) {
                        sam[p].next[ch]=clone;
                        p=sam[p].link;
                    }
                    sam[q].link=sam[cur].link=clone;
                }
            }
            last=cur;
            ps[i]=cur;
        }
        fa.resize(sum+1);
        len1.resize(sum+1);
        for(int v=1;v<=sum;++v) {
            fa[v]=sam[v].link;
            len1[v]=sam[v].len;
        }
    } // Release the SAM transition table.

    vector<int>subtree(sum+1,1),heavy(sum+1,0);
    {
        vector<int>count(n+1,0),order(sum);
        for(int v=1;v<=sum;++v) {
            ++count[len1[v]];
        }
        for(int i=1;i<=n;++i) {
            count[i]+=count[i-1];
        }
        for(int v=1;v<=sum;++v) {
            order[--count[len1[v]]]=v;
        }
        // A suffix-link parent has strictly smaller maximum length.
        for(int i=sum-1;i>0;--i) {
            int v=order[i];
            int p=fa[v];
            subtree[p]+=subtree[v];
            if(heavy[p]==0 || subtree[v]>subtree[heavy[p]]) {
                heavy[p]=v;
            }
        }
    }

    vector<int>top(sum+1),pos(sum+1);
    vector<int>lo(sum+1),hi(sum+1);
    vector<int>cs(sum+1),fb(sum+1,0);

    vector<Block>blocks(sum+5);
    vector<int>fi;
    fi.reserve(sum);
    int ub=0;
    auto ab=[&]() -> int {
        if(!fi.empty()) {
            int id=fi.back();
            fi.pop_back();
            return id;
        }
        return ++ub;
    };

    // Only contiguity within each heavy chain is needed.
    int timer=0;
    for(int head=1;head<=sum;++head) {
        if(head!=1 && heavy[fa[head]]==head) {
            continue;
        }
        int begin=timer+1;
        for(int v=head;v!=0;v=heavy[v]) {
            top[v]=head;
            pos[v]=++timer;
            lo[timer]=len1[fa[v]]+1;
            hi[timer]=len1[v];
        }
        if(head==1) {
            ++begin;// Exclude the empty string.
        }
        cs[head]=begin;
        if(begin<=timer) {
            int id=ab();
            blocks[id]={timer,0,0,0,0};
            fb[head]=id;
        }
    }

    SegmentTree seg(n);

    // Add or remove the capped contribution of one block.
    auto cc=[&](int lp,int rp,int a,int b,int c,int delta) {
        if(b==0) {
            return;
        }
        int A=lo[lp];
        int H=min(hi[rp],a-b);
        if(A>H) {
            return;
        }
        int l=c-H+2;
        int r=b-A+1;
        seg.add(l,r,delta);
        if(H>A && b-c>=2) {
            seg.add(l+1,r-1,delta);
        }
    };

    auto up=[&](int head,int ep,int timestamp) {
        int lp=cs[head];
        int oi=fb[head];
        int nh=0,nt=0;

        while(lp<=ep) {
            int id=oi;
            Block old=blocks[id];
            cc(lp,old.r1,old.a,old.b,old.c,-1);
            int pr=min(old.r1,ep);

            if(old.r1<=ep) {
                oi=old.next;
                fi.push_back(id);
            }
            else {
                // The unmodified suffix keeps this old block node.
                oi=id;
                cc(ep+1,old.r1,old.a,old.b,old.c,+1);
            }

            // New history is (timestamp, old.a, old.b).
            if(nt!=0 && blocks[nt].b==old.a && blocks[nt].c==old.b) {
                blocks[nt].r1=pr;
            }
            else {
                int z=ab();
                blocks[z]={pr,timestamp,old.a,old.b,0};
                if(nt!=0) {
                    blocks[nt].next=z;
                }
                else {
                    nh=z;
                }
                nt=z;
            }
            lp=pr+1;
        }

        blocks[nt].next=oi;
        fb[head]=nh;

        // Insert contributions after all equal adjacent new blocks merge.
        lp=cs[head];
        for(int id=nh;id!=oi;id=blocks[id].next) {
            const Block&b=blocks[id];
            cc(lp,b.r1,b.a,b.b,b.c,+1);
            lp=b.r1+1;
        }
    };

    ll ans=0;
    for(int r=1;r<=n;++r) {
        int v=ps[r];
        while(v!=1) {
            int head=top[v];
            up(head,pos[v],r);
            if(head==1) {
                break;
            }
            v=fa[head];
        }
        ans+=seg.co();
    }

    printf("%lld\n",ans);
    return 0;
}

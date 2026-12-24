#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef pair<ull,int> P;
typedef pair<ull,ull> Q;
const int N=2e5+10,B=750,K=6;

int n,m,l,r,op,st[7][64],ix[7][K],sc[7];
ull a[N],x;

int pop(ull x) {
    return __builtin_popcountll(x);
}

ull bit(ull x) {
    return x&-x;
}

int pack(ull x,ull S) {
    int res=0,i=0;
    while(S) {
        if(x&bit(S))res|=1<<i;
        S-=bit(S);
        ++i;
    }
    return res;
}

ull unpack(int x,ull S) {
    ull res=0;
    while(x) {
        if(x&1)res|=bit(S);
        S-=bit(S),x>>=1;
    }
    return res;
}

struct region {
    int t,d;
    ull a,S,b,w[K];
    bool z;

    void pair(ull x,ull y) {
        t=2,a=x,S=x^y,d=pop(S),b=0;
        fill(w,w+K,0);
        if(d>6)return;
        for(int i=0;i<(1<<d);++i) {
            int k=pop(i);
            if(max(k,d-k)<=3)b|=1ull<<i;
            if(st[d][i]>=0)w[st[d][i]]=~S;
        }
    }

    bool has(int i,ull y) const {
        if(!y)return (b>>i)&1;
        int j=st[d][i];
        return j>=0 && !(y&(y-1)) && (w[j]&y);
    }

    bool near(ull x) const {
        ull y=x^a;
        int h=pop(y);
        if(t==0) {
            if(h<=2)return true;
            return h<=4 && (h<=3 || !z) && !(S&~y);
        }
        if(t==1) {
            for(int i=0;i<d;++i) {
                if(pop(w[i]^x)>3)return false;
            }
            return true;
        }
        if(d>6)return false;
        return has(pack(y,S),y&~S);
    }

    ull star(ull x,ull q) const {
        if(!q)return 0;
        ull y=x^a;
        int h=pop(y);
        if(t==0) {
            ull res=0,s=S&~y;
            if(h<=3)res=q&y;
            else if(h<=5 && (h<=4 || !z) && !s)res=q&y&~S;
            if(h<=1)res|=q&~y;
            else if(h<=3 && (h<=2 || !z)) {
                if(!s)res|=q&~y;
                else if(!(s&(s-1)))res|=q&s;
            }
            return res;
        }
        if(t==1) {
            for(int i=0;i<d && q;++i) {
                ull S=x^w[i];
                int h=pop(S);
                if(h>4)return 0;
                if(h>2)q&=S;
            }
            return q;
        }
        if(d>6)return 0;
        int i=pack(y,S),j=st[d][i];
        ull v=y&~S,res=0;
        if(!v) {
            if(j>=0)res=q&w[j];
        }
        else if(!(v&(v-1))) {
            if((b>>i)&1)res=q&v;
        }
        else if(j>=0 && pop(v)==2) {
            ull c=bit(v),e=v^c;
            if(w[j]&e)res|=q&c;
            if(w[j]&c)res|=q&e;
        }
        ull p=S;
        int k=0;
        while(p) {
            ull c=bit(p);
            if((q&c) && has(i^(1<<k),v))res|=c;
            p^=c;
            ++k;
        }
        return res;
    }

    void cut(ull x) {
        ull s=b;
        while(s) {
            int i=__builtin_ctzll(s);
            if(pop((a^unpack(i,S))^x)>3)b^=1ull<<i;
            s-=bit(s);
        }
        if(d>6)return;
        for(int j=0;j<sc[d];++j) {
            if(!w[j])continue;
            ull y=(a^unpack(ix[d][j],S))^x;
            int k=pop(y);
            if(k>4)w[j]=0;
            else if(k>2)w[j]&=y;
        }
    }

    void cut(const region &o) {
        if(o.t==2 && o.S==S && o.a==a) {
            b&=o.b;
            for(int j=0;j<K;++j) {
                w[j]&=o.w[j];
            }
            return;
        }
        ull s=b;
        while(s) {
            int i=__builtin_ctzll(s);
            if(!o.near(a^unpack(i,S)))b^=1ull<<i;
            s-=bit(s);
        }
        if(d>6)return;
        for(int j=0;j<sc[d];++j) {
            if(w[j])w[j]=o.star(a^unpack(ix[d][j],S),w[j]);
        }
    }

    bool empty() const {
        if(t!=2 || b)return false;
        for(ull x:w) {
            if(x)return false;
        }
        return true;
    }

    void finish(ull x,ull y,const vector<P> &v) {
        pair(x,y);
        for(auto &[a,c]:v) {
            if(empty())break;
            cut(a);
        }
    }

    void build(const vector<P> &v) {
        ull q=v[0].first;
        for(auto &[x,c]:v) {
            if(pop(x^q)>=3) {
                finish(q,x,v);
                return;
            }
        }
        ull s=0,p=0;
        for(auto &[x,c]:v) {
            ull y=x^q;
            if(pop(y)==1)s|=y;
            else if(y)p=y;
        }
        if(!p) {
            t=0,a=q,S=s,z=true;
            return;
        }
        ull v1[2],v2[2];
        int n1=0,n2=0;
        ull b1=bit(p);
        for(auto &[x,c]:v) {
            ull y=x^q;
            if(pop(y)!=2)continue;
            if(s&~y) {
                finish(x,q^bit(s&~y),v);
                return;
            }
            if(!(p&y)) {
                finish(x,q^p,v);
                return;
            }
            if(p==y)continue;
            if(y&b1) {
                if(n1<2)v1[n1++]=y;
                for(int i=0;i<n2;++i) {
                    if(!(v2[i]&y)) {
                        finish(x,q^v2[i],v);
                        return;
                    }
                }
            }
            else {
                if(n2<2)v2[n2++]=y;
                for(int i=0;i<n1;++i) {
                    if(!(v1[i]&y)) {
                        finish(x,q^v1[i],v);
                        return;
                    }
                }
            }
        }
        while(p) {
            ull x=q^bit(p),s=0;
            bool ok=true,eq=false;
            for(auto &[y,c]:v) {
                ull d=x^y;
                if(d&(d-1)) {
                    ok=false;
                    break;
                }
                s|=d,eq|=(!d);
            }
            if(ok) {
                t=0,a=x,S=s,z=eq;
                return;
            }
            p-=bit(p);
        }
        t=1,d=v.size();
        for(int i=0;i<d;++i) {
            w[i]=v[i].first;
        }
        return;
    }
};

struct segtree {
    struct node {
        int l,r;
        ull sum,A,O;
        bool big,ok;
        vector<P> h;
        vector<Q> g;
        region f;
    } e[N*4];

    #define l(p) e[p].l
    #define r(p) e[p].r

    vector<Q> g,h;

    int len(int p) {
        return r(p)-l(p)+1;
    }

    void set(int p,ull x) {
        auto &v=e[p];
        v.sum=x*len(p),v.A=v.O=x,v.big=false;
        v.h.assign(1,{x,len(p)}),v.g.clear();
        v.ok=false;
    }

    const region &get(int p) {
        auto &v=e[p];
        if(!v.ok)v.f.build(v.h),v.ok=true;
        return v.f;
    }

    void compact(vector<P> &h) {
        sort(h.begin(),h.end());
        int k=0;
        for(auto &[x,c]:h) {
            if(k && h[k-1].first==x)h[k-1].second+=c;
            else h[k++]={x,c};
        }
        h.resize(k);
    }

    void pull(int p) {
        auto &v=e[p],&a=e[p*2],&b=e[p*2+1];
        v.sum=a.sum+b.sum,v.A=a.A&b.A,v.O=a.O|b.O;
        v.ok=false;
        v.big=(a.big || b.big);
        v.h.clear(),v.g.clear();
        if(!v.big) {
            int i=0,j=0,n=a.h.size(),m=b.h.size();
            while(i<n || j<m) {
                if(j==m || (i<n && a.h[i].first<b.h[j].first)) {
                    v.h.push_back(a.h[i++]);
                }
                else if(i==n || b.h[j].first<a.h[i].first) {
                    v.h.push_back(b.h[j++]);
                }
                else {
                    v.h.push_back({a.h[i].first,a.h[i].second+b.h[j].second});
                    ++i,++j;
                }
                if((int)v.h.size()>B) {
                    v.big=true,v.h.clear();
                    break;
                }
            }
        }
        if(v.big) {
            const region &a=get(p*2),&b=get(p*2+1);
            if(a.empty())v.f=a;
            else if(b.empty())v.f=b;
            else if(a.t==2)v.f=a,v.f.cut(b);
            else v.f=b,v.f.cut(a);
            v.ok=true;
        }
    }

    void build(int p,int l,int r) {
        l(p)=l,r(p)=r;
        if(l==r) {
            set(p,a[l]);
            return;
        }
        int m=(l+r)/2;
        build(p*2,l,m);
        build(p*2+1,m+1,r);
        pull(p);
    }

    bool near(int p,ull x) {
        auto &v=e[p];
        return pop((v.A^x)|(v.O^x))<=3 || (v.ok && v.f.near(x));
    }


    int cnt(int p,ull x) {
        const auto &h=e[p].h;
        auto i=lower_bound(h.begin(),h.end(),P(x,0));
        return i!=h.end() && i->first==x?i->second:0;
    }

    ull val(const vector<Q> &g,ull x) {
        auto i=lower_bound(g.begin(),g.end(),Q(x,0));
        return i!=g.end() && i->first==x?i->second:x;
    }

    void compose(int p,const vector<Q> &g) {
        auto &f=e[p].g;
        if(g.size()==1 && f.size()<=1) {
            ull x=g[0].first,y=g[0].second;
            if(f.empty()) {
                f.push_back(g[0]);
                return;
            }
            if(f[0].second==x)f[0].second=y;
            if(f[0].first!=x && (cnt(p*2,x) || cnt(p*2+1,x))) {
                if(f[0].first<x)f.push_back(g[0]);
                else f.insert(f.begin(),g[0]);
            }
            f.erase(remove_if(f.begin(),f.end(),[&](Q &v){
                return v.first==v.second;
            }),f.end());
            return;
        }

        for(auto &[x,y]:f) {
            y=val(g,y);
        }
        h.clear();
        int k=0;
        for(auto &[x,y]:g) {
            while(k<(int)f.size() && f[k].first<x) {
                ++k;
            }
            if(k<(int)f.size() && f[k].first==x)continue;
            if(cnt(p*2,x) || cnt(p*2+1,x))h.push_back({x,y});
        }
        if(!h.empty()) {
            int k=f.size();
            f.insert(f.end(),h.begin(),h.end());
            inplace_merge(f.begin(),f.begin()+k,f.end());
        }
        f.erase(remove_if(f.begin(),f.end(),[&](Q &v){
            return v.first==v.second;
        }),f.end());
    }

    void add(int p,ull x,int c) {
        auto &h=e[p].h;
        auto i=lower_bound(h.begin(),h.end(),P(x,0));
        if(i!=h.end() && i->first==x)i->second+=c;
        else h.insert(i,{x,c});
    }

    bool map(int p,const vector<Q> &g) {
        auto &v=e[p];
        if(g.size()==1) {
            auto [x,y]=g[0];
            auto i=lower_bound(v.h.begin(),v.h.end(),P(x,0));
            if(i==v.h.end() || i->first!=x)return false;
            int c=i->second;
            if(c+cnt(p,y)==len(p)) {
                set(p,y);
                return true;
            }
            compose(p,g);
            v.h.erase(i);
            add(p,y,c);
            v.sum+=(y-x)*c,v.A&=y,v.O|=y,v.ok=false;
            return true;
        }

        if(v.h.size()==1) {
            ull x=v.h[0].first,y=val(g,x);
            if(x==y)return false;
            set(p,y);
            return true;
        }
        bool dif=false;
        int k=0;
        for(auto &[x,c]:v.h) {
            while(k<(int)g.size() && g[k].first<x) {
                ++k;
            }
            if(k==(int)g.size())break;
            dif|=g[k].first==x;
        }
        if(!dif)return false;
        compose(p,g);
        k=0;
        for(auto &[x,c]:v.h) {
            while(k<(int)g.size() && g[k].first<x) {
                ++k;
            }
            if(k==(int)g.size())break;
            if(g[k].first==x) {
                ull y=g[k].second;
                v.sum+=(y-x)*c,v.A&=y,v.O|=y;
                x=y;
            }
        }
        compact(v.h);
        if(v.h.size()==1)set(p,v.h[0].first);
        else v.ok=false;
        return true;
    }

    bool change(int p,ull x) {
        auto &v=e[p];
        if(near(p,x))return false;
        g.clear();
        int c=0,k=0;
        for(auto &[y,w]:v.h) {
            if(pop(y^x)>3)g.push_back({y,x}),c+=w;
        }
        if(!c)return false;
        if(c+cnt(p,x)==len(p)) {
            set(p,x);
            return true;
        }
        compose(p,g);
        for(auto &[y,w]:v.h) {
            if(pop(y^x)<=3)v.h[k++]={y,w};
            else v.sum+=(x-y)*w;
        }
        v.h.resize(k);
        add(p,x,c);
        v.A&=x,v.O|=x,v.ok=false;
        return true;
    }

    void push(int p) {
        auto &v=e[p];
        if(v.big)return;
        if(v.h.size()==1) {
            ull x=v.h[0].first;
            set(p*2,x),set(p*2+1,x);
        }
        else if(!v.g.empty()) {
            map(p*2,v.g),map(p*2+1,v.g);
        }
        v.g.clear();
    }

    bool update(int p) {
        auto &v=e[p];
        if(op==1 && near(p,x))return false;
        if(!v.big && v.h.size()==1 && v.h[0].first==x)return false;
        if(l<=l(p) && r(p)<=r) {
            if(op==3 || pop((v.A&~x)|(x&~v.O))>3) {
                set(p,x);
                return true;
            }
            if(!v.big)return change(p,x);
        }
        push(p);
        int m=(l(p)+r(p))/2;
        bool ok=false;
        if(l<=m)ok|=update(p*2);
        if(r>m)ok|=update(p*2+1);
        if(ok)pull(p);
        return ok;
    }

    ull query(int p) {
        if(l<=l(p) && r(p)<=r)return e[p].sum;
        if(!e[p].big && e[p].h.size()==1) {
            return e[p].h[0].first*(min(r,r(p))-max(l,l(p))+1);
        }
        push(p);
        int m=(l(p)+r(p))/2;
        ull res=0;
        if(l<=m)res+=query(p*2);
        if(r>m)res+=query(p*2+1);
        return res;
    }
} tr;

int main() {
    for(int d=3;d<=6;++d) {
        fill(st[d],st[d]+64,-1);
        for(int i=0;i<(1<<d);++i) {
            if(max(pop(i),d-pop(i))<=2) {
                st[d][i]=sc[d],ix[d][sc[d]++]=i;
            }
        }
    }
    int d;
    scanf("%d%d%d",&n,&m,&d);
    for(int i=1;i<=n;++i) {
        scanf("%llu",&a[i]);
    }
    tr.build(1,1,n);
    while(m--) {
        scanf("%d%d%d",&op,&l,&r);
        if(op==2)printf("%llu\n",tr.query(1));
        else {
            scanf("%llu",&x);
            tr.update(1);
        }
    }
    return 0;
}

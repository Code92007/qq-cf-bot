#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __uint128_t u128;
typedef pair<int,int> P;
const int N=2e5+10,M=60,K=18;
const ull mod=(1ull<<61)-1;

int n,m,q,a[N],id[N],L[N],R[N],T[N],head[N],nxt[N];
int mi[N][M],mx[N][M],sum[M][N],lc[N][M];
int fa[N],st[N],p[N],sz[N],down[N],c[M+1][M+1];
unsigned char ord[N][M];
ull s[N],seed;

ull mul(ull a,ull b) {
    u128 z=(u128)a*b;
    ull x=(z&mod)+(z>>61);
    return x>=mod?x-mod:x;
}

struct H {
    ull a,b;

    H operator+(H x) const {
        ull u=a+x.a,v=b+x.b;
        return {u>=mod?u-mod:u,v>=mod?v-mod:v};
    }

    H operator-(H x) const {
        return {a>=x.a?a-x.a:a+mod-x.a,b>=x.b?b-x.b:b+mod-x.b};
    }

    H operator*(H x) const {
        return {mul(a,x.a),mul(b,x.b)};
    }

    bool operator==(H x) const {
        return a==x.a && b==x.b;
    }
} h[M],inv[M],f[N];

H power(H a,ull k) {
    H res={1,1};
    while(k) {
        if(k&1)res=res*a;
        a=a*a,k>>=1;
    }
    return res;
}

struct hash64 {
    size_t operator()(ull x) const {
        x+=seed+0x9e3779b97f4a7c15ull;
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ull;
        x=(x^(x>>27))*0x94d049bb133111ebull;
        return x^(x>>31);
    }
};

unordered_map<ull,int,hash64> mp;

struct wavelet {
    int k,mid[K],z[K][N],p[N],q[N];
    H f[K][N];

    void build() {
        while((1<<k)<=n)++k;
        for(int i=0;i<n;++i) {
            p[i]=i+1;
        }
        for(int b=k-1;b>=0;--b) {
            for(int i=0;i<n;++i) {
                bool v=(a[p[i]]>>b&1);
                z[b][i+1]=z[b][i]+!v;
                f[b][i+1]=f[b][i];
                if(!v)f[b][i+1]=f[b][i+1]+::f[p[i]];
            }
            int l=0,r=z[b][n];
            mid[b]=r;
            for(int i=0;i<n;++i) {
                if(a[p[i]]>>b&1)q[r++]=p[i];
                else q[l++]=p[i];
            }
            copy(q,q+n,p);
        }
    }

    pair<int,H> lt(int l,int r,int x) {
        int c=0;
        H s={0,0};
        for(int b=k-1;b>=0 && l<r;--b) {
            int a=z[b][l],b1=z[b][r];
            if(x>>b&1) {
                c+=b1-a;
                s=s+f[b][r]-f[b][l];
                l+=mid[b]-a,r+=mid[b]-b1;
            }
            else l=a,r=b1;
        }
        return {c,s};
    }

    pair<int,H> query(int l,int r,int x,int y) {
        auto [a,p]=lt(l-1,r,x);
        auto [b,q]=lt(l-1,r,y+1);
        return {b-a,q-p};
    }
} tr;

int find(int x) {
    int u=x;
    while(fa[u]!=u) {
        u=fa[u];
    }
    while(x!=u) {
        int y=fa[x];
        fa[x]=u,x=y;
    }
    return u;
}

// For every bit, answer its two numeric extrema offline by right endpoint.
void prep() {
    for(int b=0;b<m;++b) {
        for(int i=1;i<=n;++i) {
            sum[b][i]=sum[b][i-1]+(s[i]>>b&1);
        }
        for(int t=0;t<2;++t) {
            int top=0;
            for(int i=1;i<=n;++i) {
                if((s[i]>>b&1)!=t)p[i]=n;
                else p[i]=t?a[i]:n-1-a[i];
                int u=i;
                fa[i]=i,sz[i]=1;
                while(top && p[st[top]]>p[i]) {
                    int v=find(st[top--]);
                    if(sz[u]<sz[v])swap(u,v);
                    fa[v]=u,sz[u]+=sz[v];
                }
                down[u]=i;
                st[++top]=i;
                for(int j=head[i];j;j=nxt[j]) {
                    int x=p[down[find(L[j])]];
                    if(t)mi[j][b]=x;
                    else mx[j][b]=n-1-x;
                }
            }
        }
    }
}

// Adjacent columns store the first row on which their suffixes differ.
void order() {
    for(int b=0;b<m;++b) {
        ord[n+1][b]=b,lc[n+1][b]=n+1;
    }
    for(int i=n;i>=1;--i) {
        int k=0;
        for(int t=0;t<2;++t) {
            int u=n+1,j=k;
            for(int b=0;b<m;++b) {
                u=min(u,lc[i+1][b]);
                int x=ord[i+1][b];
                if((s[i]>>x&1)!=t)continue;
                ord[i][k]=x;
                lc[i][k]=(k==j && k)?i:u;
                ++k,u=n+1;
            }
        }
        lc[i][0]=n+1;
    }
}

P block(int j) {
    int l=a[T[j]],r=l,k=0;
    P p[M];
    for(int b=0;b<m;++b) {
        if(mi[j][b]<mx[j][b])p[k++]={mi[j][b],mx[j][b]};
    }
    sort(p,p+k);
    int x=-1,y=-1;
    for(int i=0;i<k;++i) {
        auto [u,v]=p[i];
        if(u>y) {
            if(x<=l && l<=y)return {x,y};
            if(u>l)break;
            x=u,y=v;
        }
        else y=max(y,v);
    }
    if(x<=l && l<=y)return {x,y};
    return {l,r};
}

int solve(int j) {
    auto [l,r]=block(j);
    if(l==r)return 1;
    auto [sz,real]=tr.query(L[j],R[j],l,r);
    ull A=0,B=0;
    int w=-1;
    for(int b=0;b<m;++b) {
        if(mi[j][b]>r)continue;
        if(mx[j][b]<l) {
            B|=1ull<<b;
            continue;
        }
        int u=sum[b][R[j]]-sum[b][L[j]-1];
        if(w!=-1 && w!=u)return sz;
        w=u,A|=1ull<<b;
    }

    int d=0,k=0;
    ull S[M];
    H g[M],t[M],fix={1,1},tot={1,1};
    for(int b=0;b<m;++b) {
        if(B>>b&1)fix=fix*h[b];
    }
    int l1=L[j],r1=R[j];
    bool fresh=true;
    for(int i=0;i<m;++i) {
        int b=ord[l1][i];
        if(lc[l1][i]<=r1)fresh=true;
        if(!(A>>b&1))continue;
        if(fresh) {
            S[d]=0,g[d]=t[d]={1,1};
            ++d,k+=(s[T[j]]>>b&1),fresh=false;
        }
        S[d-1]|=1ull<<b;
        g[d-1]=g[d-1]*h[b],t[d-1]=t[d-1]*inv[b];
        tot=tot*h[b];
    }
    if(c[d][k]>=sz)return sz;

    bool ok[M+1];
    int n1=0,h1=0,h2=0;
    ull x=B;
    for(int i=0;i<=d;++i) {
        ok[i]=false;
        if(c[d][i]<=sz) {
            auto it=mp.find(x);
            if(it!=mp.end()) {
                int p=it->second;
                if(l1<=p && p<=r1 && l<=a[p] && a[p]<=r) {
                    ok[i]=true,n1+=c[d][i];
                    if(i*2<=d)h1=max(h1,i);
                    else h2=max(h2,d-i);
                }
            }
        }
        if(i<d)x|=S[i];
    }
    if(n1!=sz || !ok[k])return sz;
    // High degrees use the elementary symmetric sums of inverses.
    H f[M+1],p[M+1];
    fill(f,f+h1+1,H{0,0});
    fill(p,p+h2+1,H{0,0});
    f[0]=p[0]={1,1};
    for(int i=0;i<d;++i) {
        for(int j=min(i+1,h1);j>=1;--j) {
            f[j]=f[j]+f[j-1]*g[i];
        }
        for(int j=min(i+1,h2);j>=1;--j) {
            p[j]=p[j]+p[j-1]*t[i];
        }
    }
    H est={0,0};
    for(int i=0;i<=d;++i) {
        if(!ok[i])continue;
        if(i*2<=d)est=est+f[i];
        else est=est+p[d-i]*tot;
    }
    return est*fix==real?c[d][k]:sz;
}

int main() {
    scanf("%d%d%d",&n,&m,&q);
    for(int i=1;i<=n;++i) {
        scanf("%llu",&s[i]);
        id[i]=i;
    }
    sort(id+1,id+n+1,[&](int i,int j){return s[i]<s[j];});
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    seed=rng();
    mp.reserve(n*2);
    for(int i=1;i<=n;++i) {
        a[id[i]]=i-1;
        mp.emplace(s[i],i);
    }

    uniform_int_distribution<ull> dis(1,mod-1);
    for(int b=0;b<m;++b) {
        h[b]={dis(rng),dis(rng)};
        inv[b]=power(h[b],mod-2);
    }
    for(int i=1;i<=n;++i) {
        f[i]={1,1};
        ull S=s[i];
        while(S) {
            int b=__builtin_ctzll(S);
            f[i]=f[i]*h[b],S&=S-1;
        }
    }
    for(int i=0;i<=m;++i) {
        c[i][0]=c[i][i]=1;
        for(int j=1;j<i;++j) {
            c[i][j]=min(N,c[i-1][j-1]+c[i-1][j]);
        }
    }

    for(int i=1;i<=q;++i) {
        scanf("%d%d%d",&L[i],&R[i],&T[i]);
        nxt[i]=head[R[i]],head[R[i]]=i;
    }
    prep();
    order();
    tr.build();
    for(int i=1;i<=q;++i) {
        printf("%d\n",solve(i));
    }
    return 0;
}

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=3e5+10,M=6e5+10;
const ll INF=0x3f3f3f3f3f3f3f3fll;
struct node{
    int l,r,x,y,mid,st,ed;
};
int n,k,d,tot,a[N],cnt[N],px[N],py[N];
ll sum[N],all[N],dx[M],dy[M],dc[M];
vector<int> g[N],pos[N],qx,qy;
vector<ll> pre[N];
vector<node> cur,nxt;
ll cost(int id,int x){
    int p=upper_bound(g[id].begin(),g[id].end(),x)-g[id].begin();
    int m=g[id].size();
    return (ll)x*p-pre[id][p]+pre[id][m]-pre[id][p]-(ll)x*(m-p);
}
void add(int l,int r,ll x,ll y,ll c){
    if(l>=r)return;
    dx[l]+=x;dx[r]-=x;
    dy[l]+=y;dy[r]-=y;
    dc[l]+=c;dc[r]-=c;
}
ll solve(){
    cur.clear();
    cur.push_back({0,d-1,0,d-1,0,0,0});
    ll ans=INF;
    while(!cur.empty()){
        qx.clear();qy.clear();
        for(auto &u:cur){
            u.mid=(u.l+u.r)/2;
            u.st=qx.size();
            for(int j=max(u.mid,u.x);j<=u.y;++j){
                qx.push_back(u.mid);
                qy.push_back(j);
            }
            u.ed=qx.size();
        }
        int q=qx.size(),x=0,y=0;
        for(int i=0;i<d;++i){
            while(x<q && qx[x]<i){
                ++x;
            }
            while(y<q && qy[y]<i){
                ++y;
            }
            px[i]=x;py[i]=y;
        }
        memset(dx,0,sizeof(ll)*(q+1));
        memset(dy,0,sizeof(ll)*(q+1));
        memset(dc,0,sizeof(ll)*(q+1));
        for(int i=0;i<k;++i){
            int l=0,r=q,mu=g[i][(g[i].size()-1)/2];
            while(l<r){
                int mid=(l+r)/2;
                bool ok=a[qy[mid]]>=mu;
                if(ok)ok=cost(i,a[qx[mid]])<=cost(i,a[qy[mid]]);
                if(ok)r=mid;
                else l=mid+1;
            }
            if(l==q)continue;
            for(int &p:pos[i]){
                int x=px[p],y=py[p];
                add(l,y,-1,1,0);
                add(max(l,y),x,-1,-1,2ll*a[p]);
                add(max(l,x),q,1,-1,0);
            }
        }
        ll xw=0,yw=0,cw=0;
        for(int i=0;i<q;++i){
            xw+=dx[i];yw+=dy[i];cw+=dc[i];
            dc[i]=all[qy[i]]+xw*a[qx[i]]+yw*a[qy[i]]+cw;
        }
        nxt.clear();
        for(auto &u:cur){
            int best=u.st;
            for(int i=u.st+1;i<u.ed;++i){
                if(dc[i]<dc[best])best=i;
            }
            ans=min(ans,dc[best]);
            int p=qy[best];
            if(u.l<u.mid)nxt.push_back({u.l,u.mid-1,u.x,p,0,0,0});
            if(u.mid<u.r)nxt.push_back({u.mid+1,u.r,p,u.y,0,0,0});
        }
        cur.swap(nxt);
    }
    return ans;
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d%d",&n,&k);
        tot=0;
        for(int i=0;i<k;++i){
            int m;
            scanf("%d",&m);
            g[i].resize(m);
            pos[i].resize(m);
            pre[i].assign(m+1,0);
            for(int &x:g[i]){
                scanf("%d",&x);
                a[tot++]=x;
            }
            sort(g[i].begin(),g[i].end());
            for(int j=0;j<m;++j){
                pre[i][j+1]=pre[i][j]+g[i][j];
            }
        }
        sort(a,a+n);
        d=unique(a,a+n)-a;
        memset(cnt,0,sizeof(int)*d);
        for(int i=0;i<k;++i){
            for(int j=0;j<(int)g[i].size();++j){
                int p=lower_bound(a,a+d,g[i][j])-a;
                pos[i][j]=p;
                ++cnt[p];
            }
        }
        ll s=0;
        int c=0;
        for(int i=0;i<d;++i){
            sum[i]=s;
            s+=(ll)a[i]*cnt[i];
        }
        for(int i=0;i<d;++i){
            all[i]=(ll)a[i]*c-sum[i]+s-sum[i]-(ll)a[i]*(n-c);
            c+=cnt[i];
        }
        printf("%lld\n",solve());
        for(int i=0;i<k;++i){
            g[i].clear();pos[i].clear();pre[i].clear();
        }
    }
    return 0;
}

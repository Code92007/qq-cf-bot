#include<bits/stdc++.h>
using namespace std;
const int N=505;
int n,p[N],id[N],at[N],nxt[N],tot;
char s[N];
bool vis[N];
vector<int> cyc[N],f[2*N],son[N],buf;

int power(int x){
    int res=1;
    for(int i=2;i*i<=x;++i){
        int v=1;
        while(x%i==0){
            x/=i;
            v*=i;
        }
        res=max(res,v);
    }
    return max(res,x);
}

void build(){
    tot=0;
    for(int i=1;i<=n;++i){
        vis[i]=false;
        cyc[i].clear();
        son[i].clear();
    }
    for(int i=1;i<=n;++i){
        if(vis[i])continue;
        ++tot;
        for(int j=i;!vis[j];j=p[j]){
            vis[j]=true;
            id[j]=tot;
            at[j]=cyc[tot].size();
            cyc[tot].push_back(s[j]=='('?1:-1);
        }
        f[tot].assign(cyc[tot].size(),0);
        int h=power(f[tot].size());
        son[h].push_back(tot);
    }
    for(int h=n;h>1;--h){
        if(son[h].empty())continue;
        int l=1,q=2;
        while(h%q){
            ++q;
        }
        for(int &j:son[h]){
            l=lcm(l,(int)f[j].size());
        }
        f[++tot].assign(l/q,0);
        nxt[h]=tot;
        son[power(l/q)].push_back(tot);
    }
}

bool check(){
    int sum=0;
    for(int i=1;i<=n;++i){
        sum+=(s[i]=='('?1:-1);
    }
    if(sum)return false;
    build();
    for(int i=1;i<=n;++i){
        int x=id[i],m=f[x].size();
        for(int j=0;j<m;++j){
            f[x][j]+=cyc[x][(at[i]-j+m)%m];
        }
        int h=power(m);
        while(h>1){
            int l=1;
            for(int &j:son[h]){
                l=lcm(l,(int)f[j].size());
            }
            buf.assign(l,0);
            for(int &j:son[h]){
                int d=f[j].size();
                for(int k=0;k<l;k+=d){
                    for(int t=0;t<d;++t){
                        buf[k+t]+=f[j][t];
                    }
                }
            }
            x=nxt[h];
            int d=f[x].size();
            copy(buf.begin(),buf.begin()+d,f[x].begin());
            for(int k=d;k<l;k+=d){
                for(int t=0;t<d;++t){
                    f[x][t]=min(f[x][t],buf[k+t]);
                }
            }
            h=power(d);
        }
        int low=0;
        for(int &j:son[1]){
            low+=f[j][0];
        }
        if(low<0)return false;
    }
    return true;
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d%s",&n,s+1);
        for(int i=1;i<=n;++i){
            scanf("%d",&p[i]);
        }
        puts(check()?"YES":"NO");
    }
    return 0;
}

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> P;
const int N=1e5+10;
const ll B=2e9;
char s[N];
string p,q;
P st,ed;
vector<P> answer;
vector<int> g[N];
int deg[N],que[N],X[N],Y[N];
ll val[N];
bool horizontal(char c){
    return c=='L' || c=='R';
}
P dir(char c){
    if(c=='L')return {-1,0};
    if(c=='R')return {1,0};
    if(c=='U')return {0,1};
    return {0,-1};
}
bool check(vector<P> &path){
    if(path.size()!=q.size()+1)return false;
    vector<P> obs;
    for(int i=0;i<(int)q.size();++i){
        P d=dir(q[i]),a=path[i],b=path[i+1];
        obs.push_back({b.first+d.first,b.second+d.second});
        if(horizontal(q[i]))obs.push_back({q[i]=='R'?-B:B,a.second});
        else obs.push_back({a.first,q[i]=='U'?-B:B});
    }
    sort(obs.begin(),obs.end());
    obs.erase(unique(obs.begin(),obs.end()),obs.end());
    vector<P> rows,hit;
    for(auto &u:obs){
        if(u==st || u==ed || abs(u.first)>B || abs(u.second)>B)return false;
        rows.push_back({u.second,u.first});
    }
    sort(rows.begin(),rows.end());
    P now=st;
    for(char &c:p){
        P z;
        if(horizontal(c)){
            auto it=lower_bound(rows.begin(),rows.end(),P{now.second,now.first});
            if(c=='R'){
                if(it==rows.end() || it->first!=now.second)return false;
                z={it->second,it->first};
                now.first=z.first-1;
            }
            else{
                if(it==rows.begin())return false;
                --it;
                if(it->first!=now.second)return false;
                z={it->second,it->first};
                now.first=z.first+1;
            }
        }
        else{
            auto it=lower_bound(obs.begin(),obs.end(),now);
            if(c=='U'){
                if(it==obs.end() || it->first!=now.first)return false;
                z=*it;
                now.second=z.second-1;
            }
            else{
                if(it==obs.begin())return false;
                --it;
                if(it->first!=now.first)return false;
                z=*it;
                now.second=z.second+1;
            }
        }
        hit.push_back(z);
    }
    if(now!=ed)return false;
    sort(hit.begin(),hit.end());
    hit.erase(unique(hit.begin(),hit.end()),hit.end());
    answer=hit;
    return true;
}
bool rectangle(){
    char x=0,y=0;
    for(char &c:q){
        if(horizontal(c))x=c;
        else y=c;
    }
    if(!x && st.first!=ed.first)return false;
    if(!y && st.second!=ed.second)return false;
    if(x=='R' && ed.first<st.first)return false;
    if(x=='L' && ed.first>st.first)return false;
    if(y=='U' && ed.second<st.second)return false;
    if(y=='D' && ed.second>st.second)return false;
    ll l=(x=='L'?ed.first:-B+1),r=(x=='R'?ed.first:B-1);
    ll b=(y=='D'?ed.second:-B+1),t=(y=='U'?ed.second:B-1);
    vector<P> path{st};
    for(char &c:q){
        P a=path.back();
        if(c=='L')a.first=l;
        if(c=='R')a.first=r;
        if(c=='U')a.second=t;
        if(c=='D')a.second=b;
        path.push_back(a);
    }
    return check(path);
}
P rotate(P a){
    return {-a.second,a.first};
}
char rotate(char c){
    if(c=='R')return 'U';
    if(c=='U')return 'L';
    if(c=='L')return 'D';
    return 'R';
}
bool corner(){
    P a=st,b=ed;
    string z=q;
    for(int r=0;r<4;++r){
        for(int flip=0;flip<2;++flip){
            P u=a,v=b;
            string w=z;
            if(flip){
                u.first=-u.first;v.first=-v.first;
                for(char &c:w){
                    if(c=='L')c='R';
                    else if(c=='R')c='L';
                }
            }
            char last=0;
            bool ok=true,seen=false;
            for(char &c:w){
                if(c=='D')ok=false;
                if(horizontal(c))last=c;
            }
            if(!ok || last!='R' || v.first>=u.first || v.second<=u.second)continue;
            vector<P> path{u};
            for(char &c:w){
                P x=path.back();
                if(c=='L')x.first=-B+1,seen=true;
                if(c=='R')x.first=seen?v.first:B-1;
                if(c=='U' && seen)x.second=v.second;
                path.push_back(x);
            }
            for(auto &x:path){
                if(flip)x.first=-x.first;
                for(int i=0;i<r;++i){
                    x={x.second,-x.first};
                }
            }
            if(check(path))return true;
        }
        a=rotate(a);b=rotate(b);
        for(char &c:z){
            c=rotate(c);
        }
    }
    return false;
}
void add(int u,int v){
    g[u].push_back(v);
    ++deg[v];
}
bool topo(int type,int order){
    string z=q;
    if(type==1)z.erase(z.begin());
    if(type==2)z.pop_back();
    int n=z.size(),cnt=0,lx=0,ly=0;
    if(!n)return false;
    for(int i=0;i<=n;++i){
        g[i].clear();deg[i]=0;
    }
    for(int i=1;i<=n;++i){
        if(horizontal(z[i-1]))lx=i;
        else ly=i;
    }
    if(!lx || !ly)return false;
    X[0]=Y[0]=0;
    for(int i=1;i<=n;++i){
        X[i]=X[i-1];Y[i]=Y[i-1];
        int a,b;
        if(horizontal(z[i-1])){
            a=X[i-1];b=(i==lx?0:++cnt);X[i]=b;
        }
        else{
            a=Y[i-1];b=(i==ly?0:++cnt);Y[i]=b;
        }
        if(z[i-1]=='L' || z[i-1]=='D')swap(a,b);
        add(a,b);
    }
    if(horizontal(z.front())==horizontal(z.back())){
        int a=horizontal(z.front())?X[1]:Y[1];
        int b=horizontal(z.back())?X[n-1]:Y[n-1];
        if(order)swap(a,b);
        add(a,b);
    }
    int head=0,tail=0;
    for(int i=0;i<=cnt;++i){
        if(!deg[i])que[tail++]=i;
    }
    while(head<tail){
        int u=que[head++];
        for(int &v:g[u]){
            if(!--deg[v])que[tail++]=v;
        }
    }
    if(tail!=cnt+1)return false;
    int anchor=0;
    while(que[anchor]!=0){
        ++anchor;
    }
    ll l=min({st.first,st.second,ed.first,ed.second});
    ll r=max({st.first,st.second,ed.first,ed.second});
    for(int i=0;i<=cnt;++i){
        if(i<anchor)val[que[i]]=l-4ll*(anchor-i);
        if(i>anchor)val[que[i]]=r+4ll*(i-anchor);
    }
    vector<P> path;
    if(type==1)path.push_back(st);
    for(int i=0;i<=n;++i){
        ll x=X[i]?val[X[i]]:(i>=lx?ed.first:st.first);
        ll y=Y[i]?val[Y[i]]:(i>=ly?ed.second:st.second);
        path.push_back({x,y});
    }
    if(type==2)path.push_back(ed);
    return check(path);
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%lld%lld%lld%lld%s",&st.first,&st.second,&ed.first,&ed.second,s);
        p=s;q.clear();answer.clear();
        for(char &c:p){
            if(!q.empty() && horizontal(q.back())==horizontal(c))q.back()=c;
            else q.push_back(c);
        }
        bool ok=rectangle();
        if(!ok)ok=corner();
        for(int type=0;type<3 && !ok;++type){
            for(int order=0;order<2 && !ok;++order){
                ok=topo(type,order);
            }
        }
        if(!ok){
            puts("NO");
            continue;
        }
        puts("YES");
        printf("%d\n",(int)answer.size());
        for(auto &[x,y]:answer){
            printf("%lld %lld\n",x,y);
        }
    }
    return 0;
}

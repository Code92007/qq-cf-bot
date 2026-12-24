#include<bits/stdc++.h>
using namespace std;

const int N=5e5+5;
int n,a[N],b[N],d[N],p[N],lo[N],x[N],cnt[N],ans[N];

bool solve(){
    for(int i=1;i<=n;i++){
        if(a[i]-a[i-1]<0 || a[i]-a[i-1]>1 || !a[i])return false;
        if(b[i]-b[i+1]<0 || b[i]-b[i+1]>1 || !b[i])return false;
    }
    int len=b[1],r=1;
    fill(d+1,d+len+1,1);
    for(int i=1;i<=n;i++){
        while(b[r]==b[r+1]){
            r++;
        }
        bool fix=a[i]>a[i-1];
        if(i==r){
            p[i]=len;
            lo[i]=fix?a[i]:d[len];
            --len;
            ++r;
        }
        else if(fix){
            if(a[i]>=a[r])return false;
            p[i]=len;
            lo[i]=a[i];
            d[len]=a[i]+1;
        }
        else{
            int lim=min(a[i],a[r]-1);
            int j=upper_bound(d+1,d+len+1,lim)-d-1;
            if(!j)return false;
            p[i]=j;
            lo[i]=d[j]++;
        }
    }
    for(int i=n;i>=1;i--){
        int j=p[i],v=max(lo[i],d[j-1]);
        if(b[i]==b[i+1]){
            v=min(v,d[j]-1);
            if(v<lo[i])return false;
            j=upper_bound(d+1,d+j+1,v)-d;
        }
        if(v>a[i])return false;
        d[j]=x[i]=v;
    }
    fill(cnt+1,cnt+a[n]+1,0);
    for(int i=1;i<=n;i++){
        ++cnt[x[i]];
    }
    for(int i=1;i<=a[n];i++){
        cnt[i]+=cnt[i-1];
    }
    for(int i=1;i<=n;i++){
        ans[i]=cnt[x[i]]--;
    }
    return true;
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        for(int i=1;i<=n;i++){
            scanf("%d",&a[i]);
        }
        for(int i=n;i>=1;i--){
            scanf("%d",&b[i]);
        }
        b[n+1]=0;
        if(!solve()){
            puts("-1");
            continue;
        }
        for(int i=1;i<=n;i++){
            printf("%d%c",ans[i],i==n?'\n':' ');
        }
    }
    return 0;
}

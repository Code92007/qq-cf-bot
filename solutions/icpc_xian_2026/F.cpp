#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
const int N=200010;
int h[N];
bool a[N*2];
int n,m;

ll slope(ld x) {
    ll res=0;
    for(int i=0;i<=n;i++) {
        if(!h[i]) {
            continue;
        }
        ld y=2.0L*m*i-(2.0L*m+1)*x,z=n-i;
        if(y<=x&&y<=z) {
            res-=1ll*h[i]*(2ll*m+1);
        }
        else if(x<=z) {
            res+=h[i];
        }
    }
    return res;
}

int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        scanf("%d%d",&n,&m);
        fill(a,a+2*n+1,false);
        fill(h,h+n+1,0);
        for(int i=1,x;i<=n;i++) {
            scanf("%d",&x);
            a[x]=true;
        }
        for(int i=1,x;i<=n;i++) {
            scanf("%d",&x);
        }
        int cnt=0;
        ll sum=0;
        for(int i=1;i<=2*n;i++) {
            if(a[i]) {
                cnt++;
            }
            else {
                h[n-cnt]++;
                sum+=n-cnt;
            }
        }
        ld l=0,r=1.0L*n*m/(2.0L*m+1);
        for(int i=0;i<80;i++) {
            ld mid=(l+r)/2;
            if(slope(mid)>0) {
                l=mid;
            }
            else {
                r=mid;
            }
        }
        ld x=(l+r)/2,ans=sum;
        for(int i=0;i<=n;i++) {
            ans+=h[i]*min({x,2.0L*m*i-(2.0L*m+1)*x,(ld)n-i});
        }
        printf("%.12Lf\n",ans/n/n);
    }
    return 0;
}

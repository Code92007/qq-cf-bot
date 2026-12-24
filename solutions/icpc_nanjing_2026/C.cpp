#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m,k;
        scanf("%d%d%d",&n,&m,&k);
        int top=0,bottom=0,l=0,r=0;
        bool ok=true;
        for(int i=0;i<k;++i) {
            int x,y;
            ll h;
            scanf("%d%d%lld",&x,&y,&h);
            if(n>1) {
                if(x!=1 && x!=n) {
                    ok=false;
                }
                top+=x==1;
                bottom+=x==n;
            }
            if(m>1) {
                if(y!=1 && y!=m) {
                    ok=false;
                }
                l+=y==1;
                r+=y==m;
            }
        }
        if(!ok) {
            printf("%d\n",-1);
        }
        else if(n==1 && m==1) {
            printf("%d\n",0);
        }
        else {
            printf("%d\n",2*max({top,bottom,l,r})-k);
        }
    }
}

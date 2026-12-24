#include<bits/stdc++.h>
using namespace std;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,k;
        scanf("%d%d",&n,&k);
        vector<int>count(k);
        int best=0;
        for(int i=0,x;i<n;++i) {
            scanf("%d",&x);
            if(x<=k) {
                int s=((x-1-i)%k+k)%k;
                best=max(best,++count[s]);
            }
        }
        printf("%d\n",n-best);
    }
}

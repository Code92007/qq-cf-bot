#include<bits/stdc++.h>
using namespace std;

// The two adjacent transpositions form this 6-cycle on S_3:
// 123, 213, 231, 321, 312, 132.
int ts(int a,int b,int c) {
    if(a<b) {
        if(b<c) {
            return 0;
        }
        return a<c?5:2;
    }
    if(a<c) {
        return 1;
    }
    return b<c?4:3;
}

int main() {

    int mode,T;
    scanf("%d%d",&mode,&T);
    while(T--) {
        int n,k=0;
        scanf("%d",&n);
        if(mode==1) {
            scanf("%d",&k);
            --k;
        }
        vector<int>p(n);
        for(int&x:p) {
            scanf("%d",&x);
        }
        int B=1;
        while(4*B<=n) {
            B*=2;
        }
        bool mixed=B<n/3;
        if(mixed) {
            B/=2;
        }
        int X=0,Z=0;
        // B pairs, including label 0, which is an always-available neutral
        // move.
        for(int i=0;i<B;++i) {
            if(p[2*i]>p[2*i+1]) {
                X^=i;
            }
        }
        if(mixed) {
            for(int i=0;i<B;++i) {
                int j=2*B+3*i,t=ts(p[j],p[j+1],p[j+2]);
                if(t&1) {
                    X^=i;
                }
                Z=(Z+t)%3;
            }
        }
        if(mode==2) {
            printf("%d\n",Z*B+X+1);
            continue;
        }
        int dx=X^(k%B),dz=(k/B-Z+3)%3,pos;
        if(!mixed || dz==0) {
            pos=2*dx;
        }
        else {
            pos=2*B+3*dx;
            int t=ts(p[pos],p[pos+1],p[pos+2]);
            // At even states the first edge is +1, and the second is -1.
            if((dz==1 && (t&1)) || (dz==2 && !(t&1))) {
                ++pos;
            }
        }
        swap(p[pos],p[pos+1]);
        for(int i=0;i<n;++i) {
            if(i) {
                printf(" ");
            }
            printf("%d",p[i]);
        }
        printf("\n");
    }
}

#include<bits/stdc++.h>
using namespace std;

int main() {

    int n;
    scanf("%d",&n);

    vector<int>a(n+2,0),pos(n+1,0);
    for(int i=1;i<=n;++i) {
        scanf("%d",&a[i]);
        pos[a[i]]=i;
    }

    vector<unsigned char>removed(n+2,0);
    int best=0;

    for(int r=1;r<=n;++r) {
        array<int,4>v{};
        int m=0;

        auto ac=[&](int c) {
            if(c<1 || c>n) {
                return;
            }
            int row=pos[c];
            for(int i=0;i<m;++i) {
                if(v[i]==row) {
                    return;
                }
            }
            v[m++]=row;
        };

        if(r>1) {
            ac(a[r-1]-1);
            ac(a[r-1]+1);
        }
        if(r<n) {
            ac(a[r+1]-1);
            ac(a[r+1]+1);
        }

        int pivot=-1;
        for(int i=0;i<m;++i) {
            if(v[i]==r) {
                pivot=i;
            }
        }
        if(pivot==-1) {
            continue;
        }

        for(int S=1;S<(1<<m);++S) {
            if((S&(1<<pivot))==0) {
                continue;
            }
            int cnt=__builtin_popcount(static_cast<unsigned>(S));
            if(cnt<=best) {
                continue;
            }

            array<int,4>rows{};
            int k=0;
            for(int i=0;i<m;++i) {
                if(S&(1<<i)) {
                    int x=v[i];
                    rows[k++]=x;
                    removed[x]=1;
                }
            }

            bool ok=true;
            for(int i=0;i<k && ok;++i) {
                int x=rows[i];
                bool hu=(x>1 && !removed[x-1]);
                bool hd=(x<n && !removed[x+1]);

                for(int j=0;j<k;++j) {
                    int c=a[rows[j]];
                    bool covered=(hu && abs(a[x-1]-c)==1) ||
                                  (hd && abs(a[x+1]-c)==1);
                    if(!covered) {
                        ok=false;
                        break;
                    }
                }
            }

            for(int i=0;i<k;++i) {
                removed[rows[i]]=0;
            }

            if(ok) {
                best=cnt;
            }
        }
    }

    printf("%d\n",n-best);
    return 0;
}

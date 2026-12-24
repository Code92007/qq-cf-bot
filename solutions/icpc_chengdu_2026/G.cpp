#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

using int64=ll;

bool bc(int n,const vector<int>&a,int64 m,const vector<int>&d,
        const vector<int>&b,vector<unsigned char>&ans) {
    if(m<0 || m>1LL*n*(n-1)/2) {
        return false;
    }
    for(int i=1;i<n;++i) {
        if(d[i]<0 || d[i]>=n) {
            return false;
        }
        if(b[i]<0 || b[i]>1) {
            return false;
        }
    }

    ans.assign(n*n,0);
    vector<int>ad(n,0);
    int64 ae=0;

    for(int i=1;i<n;++i) {
        ans[i]=ans[i*n]=static_cast<unsigned char>(b[i]);
        ad[0]+=b[i];
        ad[i]+=b[i];
        ae+=b[i];
    }

    for(int i=1;i<n;++i) {
        for(int j=i+1;j<n;++j) {
            int64 x=static_cast<int64>(a[i*n+j])-m+d[i]+d[j];
            if(x<0 || x>1) {
                return false;
            }
            ans[i*n+j]=ans[j*n+i]=static_cast<unsigned char>(x);
            ad[i]+=static_cast<int>(x);
            ad[j]+=static_cast<int>(x);
            ae+=x;
        }
    }

    if(ae!=m) {
        return false;
    }
    for(int i=1;i<n;++i) {
        if(ad[i]!=d[i]) {
            return false;
        }
    }
    return true;
}

vector<unsigned char>rec(int n,const vector<int>&a) {
    vector<unsigned char>ans;

    // Code uses vertices 0..n-1; vertex 0 is the special vertex.
    if(n==4) {
        ans.assign(n*n,0);
        for(int v=1;v<n;++v) {
            int p=-1,q=-1;
            for(int u=1;u<n;++u) {
                if(u==v) {
                    continue;
                }
                if(p==-1) {
                    p=u;
                }
                else {
                    q=u;
                }
            }
            ans[v]=ans[v*n]=static_cast<unsigned char>(a[p*n+q]);
        }
        return ans;
    }

    vector<int64>rs(n,0);
    int64 sum=0;
    for(int i=1;i<n;++i) {
        for(int j=1;j<n;++j) {
            if(i!=j) {
                rs[i]+=a[i*n+j];
            }
        }
        sum+=rs[i];
    }

    const int c=n-4;
    const int64 Q=sum/(n-3);
    const int64 me=1LL*n*(n-1)/2;
    vector<int>d(n,0),b(n,0);

    if(n==5) {
        for(int S=0;S<(1<<(n-1));++S) {
            int s=0;
            for(int i=1;i<n;++i) {
                b[i]=(S>>(i-1))&1;
                s+=b[i];
            }

            int64 m=Q-2LL*s;
            if(m<0 || m>me) {
                continue;
            }

            bool ok=true;
            for(int i=1;i<n;++i) {
                int64 deg=m+s-rs[i]-b[i];
                if(deg<0 || deg>=n) {
                    ok=false;
                    break;
                }
                d[i]=static_cast<int>(deg);
            }
            if(ok && bc(n,a,m,d,b,ans)) {
                return ans;
            }
        }
    }
    else {
        int64 lo=0;
        int64 numerator=Q-2LL*(n-1);
        if(numerator>0) {
            lo=(numerator+c-1)/c;
        }
        int64 hi=min(Q/c,me);

        for(int64 m=lo;m<=hi;++m) {
            int64 ts=Q-c*m;
            if(ts<0 || ts%2!=0) {
                continue;
            }
            int64 s=ts/2;
            if(s<0 || s>n-1) {
                continue;
            }

            bool ok=true;
            int sb=0;
            for(int i=1;i<n;++i) {
                int64 val=c*m+s-rs[i];
                if(val<0) {
                    ok=false;
                    break;
                }
                int64 deg=val/c;
                int64 rem=val%c;
                if(deg>=n || rem>1) {
                    ok=false;
                    break;
                }
                d[i]=static_cast<int>(deg);
                b[i]=static_cast<int>(rem);
                sb+=b[i];
            }
            if(!ok || sb!=s) {
                continue;
            }
            if(bc(n,a,m,d,b,ans)) {
                return ans;
            }
        }
    }

    // The statement guarantees that a solution exists.
    assert(false && "No valid candidate found");
    return {};
}

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<int>a(n*n);
        for(int&x:a) {
            scanf("%d",&x);
        }

        vector<unsigned char>ans=rec(n,a);
        string output;
        output.reserve(static_cast<size_t>(2)*n*n);
        for(int i=0;i<n;++i) {
            for(int j=0;j<n;++j) {
                output.push_back(static_cast<char>('0'+ans[i*n+j]));
                output.push_back(j+1==n?'\n':' ');
            }
        }
        printf("%s",(output).c_str());
    }
    return 0;
}

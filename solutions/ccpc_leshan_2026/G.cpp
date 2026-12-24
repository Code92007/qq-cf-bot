#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353;
struct Matrix {
    array<array<ll,2>,2>a{};
};
Matrix identity() {
    Matrix x;
    x.a[0][0]=x.a[1][1]=1;
    return x;
}
Matrix operator*(const Matrix&x,const Matrix&y) {
    Matrix z;
    for(int i=0;i<2;++i) {
        for(int j=0;j<2;++j) {
            for(int k=0;k<2;++k) {
                z.a[i][j]=(z.a[i][j]+x.a[i][k]*y.a[k][j])%mod;
            }
        }
    }
    return z;
}
int main() {

    int n,q;
    scanf("%d%d",&n,&q);
    vector<ll>x(n),a(n);
    for(ll&v:x) {
        scanf("%lld",&v);
    }
    for(ll&v:a) {
        scanf("%lld",&v);
    }
    int size=1;
    while(size<n-1) {
        size*=2;
    }
    vector<Matrix>tree(size*2,identity());
    auto leaf=[&](int i) {
        ll gap=x[i+1]-x[i];
        Matrix m;
        m.a[0][0]=a[i+1]<=gap;
        m.a[0][1]=1;
        m.a[1][0]=a[i]+a[i+1]<=gap;
        m.a[1][1]=a[i]<=gap;
        return m;
    };
    for(int i=0;i+1<n;++i) {
        tree[size+i]=leaf(i);
    }
    for(int i=size-1;i;--i) {
        tree[i]=tree[i*2]*tree[i*2+1];
    }
    auto update=[&](int i) {
        if(i<0 || i+1>=n) {
            return;
        }
        int p=size+i;
        tree[p]=leaf(i);
        while(p>1) {
            p/=2;
            tree[p]=tree[p*2]*tree[p*2+1];
        }
    };
    auto print=[&]() {
        ll ans=0;
        for(auto row:tree[1].a) {
            for(ll v:row) {
                ans+=v;
            }
        }
        printf("%lld\n",ans%mod);
    };
    print();
    while(q--) {
        int p;
        ll v;
        scanf("%d%lld",&p,&v);
        --p;
        a[p]=v;
        update(p-1);
        update(p);
        print();
    }
}

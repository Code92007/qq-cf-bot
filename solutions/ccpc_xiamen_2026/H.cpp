#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Job {
    ll width;
    ll deadline;
};

int main() {

    int n;
    ll A,B,C;
    if(!((scanf("%d%lld%lld%lld",&n,&A,&B,&C)==4))) {
        return 0;
    }

    vector<Job>jobs;
    jobs.reserve(n);

    for(int i=0;i<n;++i) {
        ll a,b;
        scanf("%lld%lld",&a,&b);
        if(b>B) {
            continue;
        }

        const ll ml=(C*b+B-1)/B;
        const ll deadline=A-ml;
        jobs.push_back({a,deadline});
    }

    sort(jobs.begin(),jobs.end(),[](const Job&x,const Job&y) {
        if(x.deadline!=y.deadline) {
            return x.deadline<y.deadline;
        }
        return x.width<y.width;
    });

    priority_queue<ll>chosen;
    ll tw=0;

    for(const Job&job:jobs) {
        chosen.push(job.width);
        tw+=job.width;

        if(tw>job.deadline) {
            tw-=chosen.top();
            chosen.pop();
        }
    }

    printf("%d\n",(int)(chosen.size()));
    return 0;
}

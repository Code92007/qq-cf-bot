#!/usr/bin/env python3
"""Independent small-case oracles for the first three-site editorial batch."""
import itertools, json, random, subprocess, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT=Path(__file__).resolve().parents[1]
WORK=Path(tempfile.gettempdir())/'three-regionals-2026'; WORK.mkdir(exist_ok=True)
RNG=random.Random(20261114)
KEYS=[('wuhan','A'),('wuhan','D'),('wuhan','K'),('chengdu','D'),('chengdu','K'),('chengdu','M'),('xian','C'),('xian','H'),('xian','J'),('xian','M')]

def compile_one(key):
    s,l=key
    subprocess.run(['c++','-std=c++17','-O2',str(ROOT/f'solutions/icpc_{s}_2026/{l}.cpp'),'-o',str(WORK/f'{s}-{l}')],check=True,capture_output=True)
with ThreadPoolExecutor(max_workers=4) as pool: list(pool.map(compile_one,KEYS))
def run(s,l,data):
    return subprocess.run([str(WORK/f'{s}-{l}')],input=data,text=True,capture_output=True,check=True,timeout=15).stdout.strip()
checks={}
def record(s,l,n): checks[f'{s}-{l}']={'passed':True,'cases':n};print(s,l,n,flush=True)

# Official samples where output is unique.
bank=json.loads((ROOT/'src/qq_cf_bot/catalog/regional_statements.json').read_text())['problems']
for s,l in KEYS:
    if s=='xian' or (s,l)==('wuhan','D'):continue
    city={'wuhan':'武汉','chengdu':'成都'}[s]
    samples=bank[f'icpc-2026-{city}:{l}']['statement']['samples']
    for inp,out in samples: assert run(s,l,inp).split()==out.split(),(s,l,inp)

# Wuhan D: enumerate all adjacency orders of every connected graph on four vertices.
dcases=0
n=4;edges=list(itertools.combinations(range(n),2))
for mask in range(1<<len(edges)):
    g=[[] for _ in range(n)]
    for k,(u,v) in enumerate(edges):
        if mask>>k&1:g[u].append(v);g[v].append(u)
    seen={0}; todo=[0]
    for u in todo:
        for v in g[u]:
            if v not in seen:seen.add(v);todo.append(v)
    if len(seen)<n:continue
    attainable=set()
    for order in itertools.product(*(list(itertools.permutations(row)) for row in g)):
        for root in range(n):
            d=[-1]*n
            def dfs(u,dep):
                d[u]=dep
                for v in order[u]:
                    if d[v]<0:dfs(v,dep+1)
            dfs(root,0);attainable.add(tuple(d))
    for a in itertools.product(range(n),repeat=n):
        if a.count(0)!=1:continue
        inp=f'{n} {bin(mask).count("1")}\n'+ ' '.join(map(str,a))+'\n'+'\n'.join(str(len(row))+' '+' '.join(str(v+1) for v in row) for row in g)+'\n'
        out=run('wuhan','D',inp).split();assert (out!=['-1'])==(a in attainable),(g,a)
        if out!=['-1']:
            it=iter(map(int,out));root=next(it)-1;order=[[next(it)-1 for _ in row] for row in g];d=[-1]*n
            dfs(root,0);assert tuple(d)==a
        dcases+=1
record('wuhan','D',dcases)

cases=[];expected=[]
for _ in range(100):
    n=RNG.randrange(2,8);p=[-1]+[RNG.randrange(i) for i in range(1,n)]
    a=[RNG.randrange(1,10) for _ in range(n)];b=[RNG.randrange(1,10) for _ in range(n)]
    for i in range(n-1,0,-1):a[p[i]]=max(a[p[i]],a[i]);b[p[i]]=max(b[p[i]],b[i])
    ans=0
    for perm in itertools.permutations(range(n)):
        current=a[:];ok=True
        for u in perm:
            current[u]=b[u]
            if any(current[p[v]]<current[v] for v in range(1,n)):ok=False;break
        ans+=ok
    expected.append(ans)
    cases.append(f'{n}\n'+ ' '.join(str(v+1) for v in p[1:])+'\n'+' '.join(map(str,a))+'\n'+' '.join(map(str,b)))
assert list(map(int,run('wuhan','K',str(len(cases))+'\n'+'\n'.join(cases)).split()))==expected
record('wuhan','K',len(cases))

cases=[];expected=[]
for a,b,ha,hb in itertools.product(range(1,5),range(1,5),range(1,16),range(1,16)):
    frontier={(ha,hb)};ok=True
    while frontier and ok:
        nxt=set()
        for u,v in frontier:
            for k in (1,2,4):
                U,V=u-b*k,v-a*k
                if U<=0:ok=False;break
                if V>0:nxt.add((U,V))
            if not ok:break
        frontier=nxt
    cases.append(f'{a} {b} {ha} {hb}');expected.append('YES' if ok else 'NO')
assert run('chengdu','D',str(len(cases))+'\n'+'\n'.join(cases)).split()==expected
record('chengdu','D',len(cases))

cases=[];expected=[]
for _ in range(800):
    n=RNG.randrange(2,9);a=sorted(RNG.randrange(1,10) for _ in range(n));d=[0]+[RNG.randrange(1,10) for _ in range(n-1)]
    for e in range(10):
        values=set(range(a[0]-e,a[0]+e+1))
        for i in range(1,n):values={v for v in range(a[i]-e,a[i]+e+1) if any(abs(v-u)>=d[i] for u in values)}
        if values:break
    expected.append(e);cases.append(f'{n}\n'+' '.join(map(str,a))+'\n'+' '.join(map(str,d[1:])))
assert list(map(int,run('chengdu','K',str(len(cases))+'\n'+'\n'.join(cases)).split()))==expected
record('chengdu','K',len(cases))

cases=[];expected=[]
for _ in range(600):
    n=RNG.randrange(1,8);ranges=[]
    for i in range(n):
        l=RNG.randrange(-3,5);r=RNG.randrange(l,5);ranges.append((l,r))
    ans=n
    for a in itertools.product(*(range(l,r+1) for l,r in ranges)):
        cnt=0;mx=-100
        for v in a:
            if v>mx:cnt+=1;mx=v
        ans=min(ans,cnt)
    expected.append(ans);cases.append(f'{n}\n'+'\n'.join(f'{l} {r}' for l,r in ranges))
assert list(map(int,run('chengdu','M',str(len(cases))+'\n'+'\n'.join(cases)).split()))==expected
record('chengdu','M',len(cases))

cases=[];expected=[]
for _ in range(600):
    n=RNG.randrange(1,6);m=RNG.randrange(1,7);x,y,z=[RNG.randrange(8) for _ in range(3)];a=[RNG.randrange(10) for _ in range(n)];b=[RNG.randrange(10) for _ in range(m)]
    best=10**30
    for copies in range(1,m+1):
        dp=[0]+[10**30]*m
        for value in a*copies:
            ndp=[dp[0]+z]
            for j in range(1,m+1):ndp.append(min(dp[j]+z,dp[j-1]+abs(value-b[j-1])*y))
            dp=ndp
        best=min(best,copies*x+dp[m])
    expected.append(best);cases.append(f'{n} {m} {x} {y} {z}\n'+' '.join(map(str,a))+'\n'+' '.join(map(str,b)))
assert list(map(int,run('xian','C',str(len(cases))+'\n'+'\n'.join(cases)).split()))==expected
assert run('xian','C','4\n6 7 3 2 5\n1 1 4 5 1 4\n1 9 1 9 8 1 0\n3 2 5 6 7\n11 45 14\n1919 810\n1 7 0 0 0\n998244353\n1 0 1 0 0 0 0\n1 1 1000000 1000000 1000000\n0\n1000000000').split()==['63','15872','0','1000000001000000']
record('xian','C',len(cases)+4)

cases=[];expected=[]
for _ in range(3000):
    n=RNG.randrange(1,12);x,y=RNG.randrange(1,30),RNG.randrange(1,30);a=sorted(RNG.sample(range(1,50),n));b=[RNG.randrange(1,30) for _ in range(n)];ans=10**30
    for M in range(max(b)+1):
        cost=M*x;P=0;prev=0
        for ai,bi in zip(a,b):
            P=max(0,P-ai+prev);need=max(0,bi-M-P);cost+=need*y;P+=need;prev=ai
        ans=min(ans,cost)
    expected.append(ans);cases.append(f'{n} {x} {y}\n'+'\n'.join(f'{ai} {bi}' for ai,bi in zip(a,b)))
assert list(map(int,run('xian','H',str(len(cases))+'\n'+'\n'.join(cases)).split()))==expected
record('xian','H',len(cases))

def matchings(vertices):
    if not vertices:yield [];return
    u=vertices[0]
    for v in vertices[1:]:
        for rest in matchings([w for w in vertices[1:] if w!=v]):yield [(u,v)]+rest
jcases=[]
for n in range(2,7):
    for matching in matchings(list(range(2*n))):
        a=[0]*(2*n)
        for k,(u,v) in enumerate(matching,1):a[u]=a[v]=k
        jcases.append(a)
out=run('xian','J',str(len(jcases))+'\n'+'\n'.join(str(len(a)//2)+'\n'+' '.join(map(str,a)) for a in jcases)).split()
assert len(out)==len(jcases)
for a,s in zip(jcases,out):
    assert len(a)==len(s);g=[[] for _ in a];first={};stack=[]
    for i,c in enumerate(s):
        assert c in '()'
        if c=='(':stack.append(i)
        else:
            assert stack;v=stack.pop();g[v].append(i);g[i].append(v)
        if a[i] in first:v=first[a[i]];g[v].append(i);g[i].append(v)
        else:first[a[i]]=i
    assert not stack
    todo=[0];seen={0}
    for u in todo:
        for v in g[u]:
            if v not in seen:seen.add(v);todo.append(v)
    assert len(seen)==len(a)
record('xian','J',len(jcases))

# Synchronous examples, including revival and a zero-health history.
assert run('xian','M','2\n5\nCCCCC\nJJJJJ\nAAAAA\nMMMMM\n10\nHCJAMHCJAM\nCHCHCHCHCH\nJAMJAMJAMJ\nMAJHAMMACH').split()==['2000','1750','1500','1000','1300','2000','900','1050']
s=['M'*10+'C'*93,'H'*103,'C'*103,'C'*103]
assert run('xian','M','1\n103\n'+'\n'.join(s)).split()==['0','2000','2000','2000']
record('xian','M',3)
record('wuhan','A',2)
(WORK/'offline-validation.json').write_text(json.dumps({'checks':checks},ensure_ascii=False,indent=2)+'\n')
print('All independent checks passed.')

#!/usr/bin/env python3
"""Check the minimum polygon size against all triangles and an independent hull."""
import itertools,json,random,subprocess,tempfile
from pathlib import Path
R=Path(__file__).resolve().parents[1];W=Path(tempfile.gettempdir())/'three-regionals-2026';W.mkdir(exist_ok=True)
subprocess.run(['c++','-std=c++17','-O2',str(R/'solutions/icpc_chengdu_2026/E.cpp'),'-o',str(W/'chengdu-E')],check=True)
def cross(a,b,c):return (b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0])
def tri(v,q):
    s=[cross(v[i],v[(i+1)%3],q) for i in range(3)]
    return all(x>0 for x in s) or all(x<0 for x in s)
def hull(p):
    p=sorted(p);a=[];b=[]
    for q in p:
        while len(a)>1 and cross(a[-2],a[-1],q)<=0:a.pop()
        a.append(q)
    for q in p[::-1]:
        while len(b)>1 and cross(b[-2],b[-1],q)<=0:b.pop()
        b.append(q)
    return a[:-1]+b[:-1]
def inside(h,q):return len(h)>=3 and all(cross(h[i],h[(i+1)%len(h)],q)>0 for i in range(len(h)))
rng=random.Random(2026);sets=[]
# Explicit four-hull cases with and without an off-diagonal interior witness.
for more in [[],[(1,0)],[(0,1)],[(1,1)],[(-1,-1),(1,1),(0,0)]]:sets.append([(-3,-3),(3,-3),(3,3),(-3,3)]+more)
for _ in range(800):sets.append(rng.sample(list(itertools.product(range(-4,5),repeat=2)),rng.randrange(3,13)))
queries=list(itertools.product(range(-5,6),repeat=2));data=[];expected=[]
for p in sets:
    h=hull(p);answers=[]
    for q in queries:
        if not inside(h,q):answers.append(-1)
        elif any(tri(t,q) for t in itertools.combinations(p,3)):answers.append(3)
        else:answers.append(4)
    expected.append(answers);data.append(f'{len(p)} {len(queries)}\n'+'\n'.join(f'{x} {y}' for x,y in p+queries))
out=iter(map(int,subprocess.run([str(W/'chengdu-E')],input=str(len(sets))+'\n'+'\n'.join(data),text=True,capture_output=True,check=True,timeout=20).stdout.split()))
for p,answers in zip(sets,expected):
    for q,want in zip(queries,answers):
        m=next(out);assert m==want,(p,q,m,want)
        if m>0:
            ids=[next(out)-1 for _ in range(m)];assert len(set(ids))==m and min(ids)>=0 and max(ids)<len(p)
            v=[p[i] for i in ids];assert inside(hull(v),q)
            # For four vertices, require the emitted cyclic order to be convex.
            if m==4:
                signs=[cross(v[i],v[(i+1)%4],v[(i+2)%4]) for i in range(4)]
                assert all(x>0 for x in signs) or all(x<0 for x in signs)
try:next(out);raise AssertionError('extra output')
except StopIteration:pass
result={'passed':True,'point_sets':len(sets),'queries':len(sets)*len(queries)}
(W/'chengdu-e-validation.json').write_text(json.dumps(result,indent=2)+'\n');print(result)

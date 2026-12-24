from pathlib import Path
import collections,json,random,subprocess,tempfile
R=Path(__file__).resolve().parents[1];W=Path(tempfile.gettempdir())/'three-regionals-2026';W.mkdir(exist_ok=True);rng=random.Random(114)
for s,l in [('wuhan','B'),('chengdu','I')]:subprocess.run(['c++','-std=c++17','-O2',str(R/f'solutions/icpc_{s}_2026/{l}.cpp'),'-o',str(W/f'{s}-{l}')],check=True)
def run(s,l,text):return subprocess.run([str(W/f'{s}-{l}')],input=text,text=True,capture_output=True,check=True,timeout=20).stdout.strip()
cases=[];want=[]
for _ in range(5000):
    d=rng.randrange(1,8);nums=[rng.randrange(1,100) for _ in range(d)];cases.append(str(d)+'\n'+'\n'.join(bin(x)[2:] for x in nums));strings=[[0]*x for x in nums];step=0
    while True:
        cnt=collections.Counter(p for s in strings for p in zip(s,s[1:]))
        if not cnt:want.append('-1');break
        (x,y),f=min(cnt.items(),key=lambda p:(-p[1],p[0]))
        if x!=y:want.append(f'{step} {x} {y} {f}');break
        step+=1
        for i,s in enumerate(strings):
            out=[];j=0
            while j<len(s):
                if j+1<len(s) and (s[j],s[j+1])==(x,y):out.append(step);j+=2
                else:out.append(s[j]);j+=1
            strings[i]=out
got=run('wuhan','B',str(len(cases))+'\n'+'\n'.join(cases)).splitlines();assert got==want,next((i,cases[i],got[i],want[i]) for i in range(len(want)) if got[i]!=want[i])
samples=json.loads((R/'src/qq_cf_bot/catalog/regional_statements.json').read_text())['problems']['icpc-2026-武汉:B']['statement']['samples']
for inp,out in samples:assert run('wuhan','B',inp).split()==out.split()
forests=[];data=[]
for _ in range(1000):
    n=rng.randrange(1,101);edges=[(i,rng.randrange(i)) for i in range(1,n) if rng.randrange(4)];forests.append((n,edges));data.append(f'{n} {len(edges)}\n'+'\n'.join(f'{u+1} {v+1}' for u,v in edges))
labels=run('chengdu','I','cat\n'+str(len(data))+'\n'+'\n'.join(data)).splitlines();data=[];expected=[]
for (n,edges),line in zip(forests,labels):
    a=list(map(int,line.split()));assert len(set(a))==n and min(a)>=1 and max(a)<=2*n
    p=list(range(n));rng.shuffle(p);b=[0]*n
    for u in range(n):b[p[u]]=a[u]
    data.append(str(n)+'\n'+' '.join(map(str,b)));expected.append({tuple(sorted((p[u]+1,p[v]+1))) for u,v in edges})
out=iter(map(int,run('chengdu','I','dog\n'+str(len(data))+'\n'+'\n'.join(data)).split()))
for edges in expected:
    m=next(out);got={tuple(sorted((next(out),next(out)))) for _ in range(m)};assert len(got)==m and got==edges
try:next(out);raise AssertionError('extra output')
except StopIteration:pass
(W/'extra-validation.json').write_text(json.dumps({'wuhan-B':{'passed':True,'cases':5000},'chengdu-I':{'passed':True,'cases':1000}},indent=2)+'\n')
print('Wuhan B: 5000 full BPE simulations; Chengdu I: 1000 independently permuted forests passed.')

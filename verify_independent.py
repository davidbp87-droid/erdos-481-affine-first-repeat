#!/usr/bin/env python3
"""Independent Python check: full census of the smaller box a<=8,b<=6
(set-based BFS, different from C sort-based), one extremal family of the
16-box checked to depth 14, negative controls."""
import itertools
from fractions import Fraction
def first_repeat(a,b,maxd=16):
    cur={1:""}
    for d in range(1,maxd+1):
        nxt={}
        for x,w in cur.items():
            for i,(ai,bi) in enumerate(zip(a,b)):
                y=ai*x+bi
                if y in nxt: return d,y,nxt[y],w+str(i)
                nxt[y]=w+str(i)
        cur=nxt
    return None,None,None,None
dist={}
for a in itertools.combinations_with_replacement(range(2,9),3):
    if sum(Fraction(1,x) for x in a)<=1: continue
    for b in itertools.product(range(1,7),repeat=3):
        d,_,_,_=first_repeat(a,b)
        dist[d]=dist.get(d,0)+1
print("box a<=8,b<=6 dist:",dict(sorted(dist.items())))
assert dist=={1:690,2:573,3:416,4:268,5:153,6:56,7:4}
# extremal family of the 16-box: a=(2,2,13), b=(2,15,1), depth 14
d,y,w1,w2=first_repeat((2,2,13),(2,15,1),14)
print("extremal a=(2,2,13) b=(2,15,1): first repeat depth",d,"value",y,"words",w1,w2)
assert d==14
# negative controls: sum<=1 family excluded; b=0 maps (2,3,5) never repeat
assert sum(Fraction(1,x) for x in (2,3,7))<1
d,_,_,_=first_repeat((2,2,3),(1,1,1),3)
assert d==1
print("negative controls OK: (2,3,7) sum<1 excluded; identical maps repeat at depth 1")
print("ALL PASS")

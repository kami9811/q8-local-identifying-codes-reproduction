"""Small integer table in the proof of Q8 perfect-subcode exclusion."""
from math import comb
def loss(r):return max(0,r-1)+comb(r,2)
def minloss(total,g,lo,hi):
    if not g:return 0 if total==0 else 10000
    if not lo*g<=total<=hi*g:return 10000
    q,t=divmod(total,g);return (g-t)*loss(q)+t*loss(q+1)
survivors=[]
for a in range(11):
    b=23-a
    for z in range(17):
        for s in range(17-z):
            if 4*z+s>4*a:continue
            m=16-z-s
            for k in range(a+1):
                need=minloss(b-s,m,2,8)+minloss(s,k,1,4)
                available=8*b-128+z+a-k
                if need<=available:survivors.append((a,z,s,m,k))
assert survivors==[(4,1,11,4,4),(5,2,10,4,5),(5,3,8,5,4),(5,3,8,5,5),(6,4,7,5,6)]
assert not any(3*u==2+v for u in range(9)for v in range(u//2+1))
print('Count and shell obstructions independently check out.',survivors)


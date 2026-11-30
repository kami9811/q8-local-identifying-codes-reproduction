"""Independent RUP check for the fixed 11-,12-isolate subproblems in Q8.
Replays a Glucose proof using only unit propagation in a different SAT implementation.
"""
from q8_fix_isolates import getpatterns,problem,base
from pysat.solvers import Glucose4,Minisat22
import hashlib,time
def checked(C):
    with Glucose4(bootstrap_with=C,with_proof=True)as solver:
        assert solver.solve() is False
        p=solver.get_proof()
    with Minisat22(bootstrap_with=C) as check:
        count=0
        if not check.propagate()[0]:
            return 0,'root-unsat'
        # Unit inconsistencies may already have been detected while adding source clauses.
        for line in p:
            if line.startswith('d'):continue
            lits=list(map(int,line.split()));assert lits.pop()==0
            assert not check.propagate(assumptions=[-x for x in lits])[0]
            check.add_clause(lits);count+=1
            if not lits:return count,hashlib.sha256('\n'.join(p).encode()).hexdigest()
    raise ValueError('missing empty clause')
if __name__=='__main__':
    for s in [11,12]:
        for j,S in enumerate(getpatterns(base/f'q8-dense{s}-types.txt')):
            for b in [15,16,17]:
                t=time.time();C,_=problem(S,b);print(s,j,b,*checked(C),round(time.time()-t,1),flush=True)

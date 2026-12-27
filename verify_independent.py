
import itertools
R=2
def cover(A):
    worst=10**9;bad=None
    for col in itertools.product(range(R),repeat=len(A)-1):
        col=(0,)+col;sums=set()
        for c in range(R):
            s={0}
            for a,cc in zip(A,col):
                if cc==c: s|={x+a for x in list(s)}
            sums|=s
        m=0
        while m+1 in sums: m+=1
        if m<worst: worst,bad=m,col
    return worst,bad
def exact_a(M):
    for k in range(1,M+1):
        for A in itertools.combinations(range(1,M+1),k):
            if 1 in A and cover(list(A))[0]>=M: return k,A
    return None,None
# interval witnesses (independent of cover.c / CEGAR)
expected_cover={1:1,2:2,3:3,4:4,5:5,6:6,7:7,8:8,9:9,10:10,11:21,12:25,13:34,14:39,15:43,16:55}
for k,v in expected_cover.items():
    got=cover(list(range(1,k+1)))[0]; print("interval",k,got); assert got==v
# brute-force exact a_2(M) for M<=12 (all A subsets of [1..M])
for M in range(1,13):
    k,A=exact_a(M); print("a2",M,k,A); assert k==(M if M<=11 else 11)
# negative controls
assert cover([1,2,3,4])[0]==4          # colouring 0011 leaves 5 uncovered
assert cover(list(range(1,11)))[0]==10 # size 10 interval does not cover 11
assert cover([2,3,4])[0]==0            # no 1: 1 uncovered
assert cover([*range(1,12),14])[0]==26
assert cover([*range(1,14),16])[0]==41        # corrected witness, a2(40)=a2(41)=14
assert cover([*range(1,13),14,17,18])[0]==47  # 15-element witness to 47
print("VERIFY PASS")

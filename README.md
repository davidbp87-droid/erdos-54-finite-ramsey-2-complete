# Erdős Problem #54 — exact finite Ramsey 2-complete thresholds a₂(M), M ≤ 47 (corrected 2026-12-27)

**Finite partial advance only.** This package does not solve Erdős
Problem #54 (already solved asymptotically, see below), and is not
prize-eligible.

## Problem and prior work (declared)

A set A of integers is Ramsey 2-complete if, whenever A is 2-coloured,
all sufficiently large integers are monochromatic subset sums of A.
Burr–Erdős (Glasgow Math. J. 27 (1985) 5–10) gave bounds
c(log N)² < |A∩[1,N]| < (2log₂N)³; Conlon–Fox–Pham
(arXiv:2104.14766, 2021) resolved the problem, constructing Ramsey
2-complete A with |A∩[1,N]| ≪ (log N)² and showing this is best
possible up to constants. Note the original Burr–Erdős formulation
allows sequences with repetitions; erdosproblems.com/54 states it for
a set. The finite shadow below is for a **set** (distinct elements),
as in the catalogue statement, and is a different, much more rigid
finite question: covering an initial interval [1,M] under *every*
colouring, not all large integers.

## Finite shadow and exact result

Let a₂(M) be the minimum |A|, A a set of positive integers, such that
in every 2-colouring of A, every x ∈ [1,M] is a nonempty monochromatic
subset sum of A. Exact values (`data.csv`):

- a₂(M) = M for M ≤ 10;
- a₂(M) = 11 for 11 ≤ M ≤ 21;
- a₂(M) = 12 for 22 ≤ M ≤ 26;
- a₂(M) = 13 for 27 ≤ M ≤ 34;
- a₂(M) = 14 for 35 ≤ M ≤ 41;
- a₂(M) = 15 for 42 ≤ M ≤ 47.

**Correction (2026-12-27).** The originally submitted table claimed
a₂(40) = a₂(41) = 15 and stopped at M = 43; that was REFUTED
(Erdős Problem a Day review, submission 2xydnu, 2026-12-27):
{1,…,13,16} has 14 elements and covers [1,41]. The cause was a bug in
`cegar.py`, which reported a solver time limit as "infeasible"; it now
accepts only HiGHS status 2 as infeasible and reports any time/iteration
limit as UNKNOWN. The corrected table above was verified by us
adversarially on 2026-12-27 by exhaustive search (see Method), not
merely taken from the reviewer's exhaustive values (14 for M = 35..41,
15 for M = 42..47, reviewer, 2026-12-27), which agree.

Equivalently the largest interval coverable by k distinct positive
integers is F₂(k) = k (k≤10), 21, 26, 34, 41 for k = 11, 12, 13, 14;
F₂(15) ≥ 47 (exact value not claimed here). Witnesses: A=[1..11]
covers [1,21]; A=[1..11,14] covers [1,26] (the interval [1..12] covers
only [1,25]); A=[1..13] covers [1,34]; A=[1..13,16] covers [1,41]
exactly; A=[1..12,14,17,18] (15 elements) covers [1,47] exactly.
Interval cover values for k≤16 are recomputed by `cover.c` (full
colouring enumeration) and independently in Python for k≤16 in
`verify_independent.py`, which also checks the two non-interval
witnesses above. Nothing is claimed for M ≥ 48.

## Novelty check (2026-12-26)

Checked before computing: erdosproblems.com/54 statement/status
(SOLVED; Burr–Erdős and Conlon–Fox–Pham as above);
erdosproblemaday.com board dated 2026-12-26 (#54 SOLVED, prize $100;
no December 2026 submission on this finite function located);
Zenodo/DataCite and web search for December 2026 claims (none
located for a₂(M)); OEIS search by description and by the terms
1,2,…,10,11,11,… (no matching sequence located, hence no
b-file/Links match could be checked — this limitation is declared;
the b-files returned by term search were for unrelated sequences).
Absence of a located source is not proof none exists; no priority
claim is made. This problem is not untouched in substance.

## Method and exactness

Upper bounds are the witnesses above, verified from the definition
by enumerating all 2-colourings. Lower bounds are now proved by
complete exhaustive search (`exhaustive_thresholds.c`, added
2026-12-27), with the CEGAR certificates kept only as corroboration:
any A covering [1,M] with M ≥ 11 must contain [1..11], because
A ∩ [1,11] covers [1,11] (elements > 11 cannot occur in subset sums
≤ 11) and a₂(11) = 11 (brute force over all A ⊆ [1,11] in
`verify_independent.py`), so |A ∩ [1,11]| ≥ 11, i.e. [1..11] ⊆ A.
Elements > M are useless for covering [1,M]. Hence, to test whether
k elements can cover [1,M], it suffices to enumerate the supersets of
[1..11] of size k inside [1..M] — only C(24,2) = 276 candidates for
(M,k) = (35,13) and C(31,3) = 4495 for (42,14) — and compute each
candidate's exact cover by enumerating all 2-colourings (bitmask
subset sums, a second implementation independent of `cover.c`/`adv.c`
and of CEGAR). Results (2026-12-27): max cover is 21 (k=11, M=22),
26 (k=12, M=27), 34 (k=13, M=35; best [1..13]) and 41 (k=14, M=42;
best [1..13,16]), proving the thresholds (22,11), (27,12), (35,13)
and the key new (42,14) with no solver trust. Negative controls in
the same program: [1,2,3,4] covers 4, [1..10] covers 10, [2,3,4]
covers 0. The older CEGAR/HiGHS certificates (solver-trusted,
declared) are retained in `cegar.py` with the status-2-only fix;
rerun on 2026-12-27 they confirm (11,10), (22,11), (27,12) as
INFEASIBLE with status 2, while (35,13) hit the per-call time limit
and is reported UNKNOWN (status 1) — it is not relied upon, and the
old (40,14) "infeasibility" is withdrawn as the time-limit bug above.
Deterministic seed 20261226.

Adversarial verification: `verify_independent.py` brute-forces
a₂(M) for M≤12 over all A⊆[1,M] (independent of CEGAR), recomputes
all interval/witness cover values in pure Python, and includes
negative controls ([1,2,3,4] covers only [1,4]; [1..10] does not
cover 11; a set without 1 covers nothing). `./run.sh` compiles
`cover.c`/`adv.c`/`exhaustive_thresholds.c`, recomputes interval
covers, runs the Python verifier and the exhaustive thresholds, reruns
the three corroborating CEGAR thresholds (11,10), (22,11), (27,12)
(nice -n 10), and checks SHA256SUMS.

## Authorship and disclosure

- Author / submitter: David Balsa <davidbp87@gmail.com>
- Publication consent: yes
- AI disclosure: produced with AI assistance, Muse (Meta) Spark 1.3.
  David Balsa authorized this work and did not personally check the
  mathematics. Not peer reviewed.

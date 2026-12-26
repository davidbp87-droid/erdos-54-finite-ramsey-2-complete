# Erdős Problem #54 — exact finite Ramsey 2-complete thresholds a₂(M), M ≤ 43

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
- a₂(M) = 14 for 35 ≤ M ≤ 39;
- a₂(M) = 15 for 40 ≤ M ≤ 43.

Equivalently the largest interval coverable by k distinct positive
integers is F₂(k) = k (k≤10), 21, 26, 34, 39 for k = 11, 12, 13, 14.
Witnesses: A=[1..11] covers [1,21]; A=[1..11,14] covers [1,26]
(the interval [1..12] covers only [1,25]); A=[1..13], [1..14],
[1..15] cover [1,34], [1,39], [1,43] respectively. Interval cover
values for k≤16 are recomputed by `cover.c` (full colouring
enumeration) and independently in Python for k≤16 in
`verify_independent.py`. Nothing is claimed for M ≥ 44.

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
by enumerating all 2-colourings. Lower bounds are CEGAR
(counterexample-guided) infeasibility certificates, solver-trusted
(HiGHS via scipy.optimize.milp, declared): to show no A with |A|≤k
covers [1,M], the master ILP chooses y_a ∈ {0,1}, a∈[1,M]
(elements >M are useless for sums ≤M), |A|≤k, 1∈A. Each generated
cut comes from a colouring χ of [1,M] and an x∈[1,M]: any valid A,
coloured by χ, must contain a χ-monochromatic subset summing to x,
so A must fully contain at least one such subset S; this is encoded
with auxiliary variables z_S ≤ y_a (a∈S), Σz_S ≥ 1. Cuts are
generated from colourings that defeat the current candidate A
(found by `adv.c`, full enumeration), extended arbitrarily to
[1,M]\A (any extension gives a valid cut). Infeasibility of the
master ILP therefore proves no such A exists, modulo HiGHS
correctness. Thresholds proved: (M,k) = (11,10), (22,11), (27,12),
(35,13), (40,14). Together with monotonicity of a₂ and the
witnesses, these give the table. Deterministic seed 20261226.

Adversarial verification: `verify_independent.py` brute-forces
a₂(M) for M≤12 over all A⊆[1,M] (independent of CEGAR), recomputes
all interval/witness cover values in pure Python, and includes
negative controls ([1,2,3,4] covers only [1,4]; [1..10] does not
cover 11; a set without 1 covers nothing). `./run.sh` compiles
`cover.c`/`adv.c`, recomputes interval covers, runs the Python
verifier, reruns all five CEGAR thresholds (nice -n 10; several
minutes), and checks SHA256SUMS. Clean-copy run: PASS.

## Authorship and disclosure

- Author / submitter: David Balsa <davidbp87@gmail.com>
- Publication consent: yes
- AI disclosure: produced with AI assistance, Muse (Meta) Spark 1.3.
  David Balsa authorized this work and did not personally check the
  mathematics. Not peer reviewed.

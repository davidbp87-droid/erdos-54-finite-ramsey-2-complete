# Submission — Erdős Problem #54 (finite partial advance)

- Submitter: David Balsa <davidbp87@gmail.com>
- Date: 2026-12-26
- Publication consent: yes
- AI disclosure: prepared with AI assistance (Muse (Meta) Spark 1.3).
  David Balsa authorized this work and did not personally check the
  mathematics. Not peer reviewed.

Corrected 2026-12-27 (EPAD review 2xydnu: REFUTED as first stated;
cegar.py treated a solver time limit as infeasibility, now only HiGHS
status 2 counts, timeout = UNKNOWN). Exact finite thresholds a₂(M)
(minimum size of a set A of distinct positive integers whose
monochromatic subset sums cover [1,M] under every 2-colouring):
a₂(M)=M for M≤10; 11 for 11≤M≤21; 12 for 22≤M≤26; 13 for 27≤M≤34;
14 for 35≤M≤41 (witness [1..13,16]); 15 for 42≤M≤47 (witness
[1..12,14,17,18]). Lower bounds by complete exhaustive search over
supersets of [1..11] (exhaustive_thresholds.c; 276 candidates for
(35,13), 4495 for (42,14)), no solver trust; CEGAR retained as
corroboration for the three smaller thresholds. #54 is already solved
asymptotically by Conlon–Fox–Pham (2021); this is only the exact
finite initial-interval shadow for sets, not sequences with
repetitions.

Claim, prior work and novelty check: see README.md.
Verification: `./run.sh` (includes negative controls and an
independent brute-force check for M≤12).
This is a finite partial advance only; it does not solve Erdős
Problem #54 and no prize eligibility is claimed.

Repository: https://github.com/davidbp87-droid/erdos-54-finite-ramsey-2-complete

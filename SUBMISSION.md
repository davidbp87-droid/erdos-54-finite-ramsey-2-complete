# Submission — Erdős Problem #54 (finite partial advance)

- Submitter: David Balsa <davidbp87@gmail.com>
- Date: 2026-12-26
- Publication consent: yes
- AI disclosure: prepared with AI assistance (Muse (Meta) Spark 1.3).
  David Balsa authorized this work and did not personally check the
  mathematics. Not peer reviewed.

Exact finite thresholds a₂(M) (minimum size of a set A of distinct
positive integers whose monochromatic subset sums cover [1,M] under
every 2-colouring): a₂(M)=M for M≤10; 11 for 11≤M≤21; 12 for
22≤M≤26; 13 for 27≤M≤34; 14 for 35≤M≤39; 15 for 40≤M≤43.
Witnesses and CEGAR/HiGHS infeasibility certificates (solver-trusted,
declared) are in the repository. #54 is already solved
asymptotically by Conlon–Fox–Pham (2021); this is only the exact
finite initial-interval shadow for sets, not sequences with
repetitions.

Claim, prior work and novelty check: see README.md.
Verification: `./run.sh` (includes negative controls and an
independent brute-force check for M≤12).
This is a finite partial advance only; it does not solve Erdős
Problem #54 and no prize eligibility is claimed.

Repository: https://github.com/davidbp87-droid/erdos-54-finite-ramsey-2-complete

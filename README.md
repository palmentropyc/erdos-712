# Erdős Problem 712: smaller upper bounds for Turán systems

T(n,k,r) is the least number of r-subsets of an n-set that meet the condition "every k-subset contains one of them", and
t(k,r) = lim T(n,k,r)/C(n,r) = 1 − π(K_k^(r)). This folder proves, for all n:

* t(7,6) ≤ 121/512 = 0.236328 (proof by hand; before: 499/2048 = 0.243652)
* t(9,8) ≤ 6325/32768 = 0.193024 (exhaustive computation; before: 499/2048)
* t(6,5) < 0.306545, t(7,4) < 0.085204, t(6,4) < 0.153999 (certificates; before: 0.3125, 0.086524, 0.154102)

Problem 712 itself stays open: no exact value is determined.

* `PROOF.md`: statements, proofs, sources, limits. `NOTES.md`: failed attempts, searches, doubts.
* `certificates/`: the constructions. `code/`: verifiers. `code/search/`: the search programs, not needed for the proof.
* `./run_all.sh`: runs everything (about 1 minute with 7 processes, `JOBS=7`, about 3.5 minutes of serial work; needs python3 with numpy, a C++17 compiler and GMP). It exits non-zero if any check fails.

## Use of AI

Claude Opus 5.6 in Claude Code wrote proof, code and text at the request of Daniel Seijo; no human mathematician has checked it.

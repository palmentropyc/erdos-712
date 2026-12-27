# Notes on Problem 712

## Search for prior work (27 December 2026)

First pass (before the computation): the problem page on erdosproblemaday.com and its six linked submissions (5w7b9e, 9rsx87, t6hasp, j2zuge, bw2uyy, pqma4r),
arXiv listing and API, OpenAlex, Zenodo, Semantic Scholar citation lists of the classical papers, general web search.

Second pass (DataCite and OpenAlex through one script, 29 queries), before finishing:

| query | DataCite hits | relevant content |
|---|---|---|
| Erdős Problem 712 | 9 | Lean check of Ma–Zhao (r = 3); Zarankiewicz numbers. Nothing on these (k,r) |
| "712" AND (Erdős OR Erdos) | 12 | same |
| "Turán density" AND hypergraph | 108 (newest 25 read by title) | flag-algebra bounds from the other side: K_5^(4), K_6^(5), tetrahedron |
| "Turán system" OR "Turán systems" | 18 | arXiv 2501.15457, 2612.38780 (lower bounds or asymptotic) |
| "Turán numbers" AND "complete" AND hypergraph | 16 | T(13,7,4) = 39 and T(14,7,4) = 56 (finite n), arXiv 2009.12955 |
| K_7^{(6)}, K_7^6, t(7,6), T(n,7,6) | 9 | nothing on the subject |
| "121/512" | 6 | nothing on the subject |
| t(6,5), K_6^{(5)}, T(n,6,5) | 7 | zenodo 24864092: lower bound for t(6,5); asks for better constructive upper bounds |
| t(9,8), 6325/32768 | 8 | nothing on the subject |
| Turán AND upper bound AND covering AND random | 28 | nothing at these (k,r) |
| Turan hypergraph construction density | 0 | – |
| Turán with 6-uniform / 5-uniform / 4-uniform | 1 / 7 / 24 | zenodo 23605788 (4-graphs, other side), arXiv 2411.01782 |
| "complete r-graph" AND density | 3 | – |
| "Turan density" AND "upper bound" | 13 | tetrahedron, other side |
| "Turan number" AND "covering design" | 2 | C(13,7,5) = 78 |
| "t(r+1,r)" OR ("r+1" AND Turan AND hypergraph) | 15 | arXiv 2406.07443 |
| "17/64" AND Turan; "499/2048" | 0; 0 | – |
| "5/16" AND Turan | 13 | nothing below 5/16 for (5,4) or (6,5) |
| daisy AND hypergraph | 7 | arXiv 2611.38695, 2612.21140, 2611.25244: daisies, not complete r-graphs |
| Sidorenko AND Turán AND construction | 10 | arXiv 2009.12955 |
| "Turán density" AND "lower bound" AND (K_6 OR K_7 OR K_9) | 2 | nothing at these values |
| Turán AND parity AND hypergraph | 14 | arXiv 2606.22828 (tight cycles) |
| "Turan systems" AND "upper bounds" | 4 | arXiv 2608.23967 (known to us) |
| "391/512" OR "0.236328" | 2 | nothing on the subject |
| complete r-uniform hypergraph Turán density construction random graph parity | 0 | – |
| covering design asymptotic density C(n,n-6,n-7) | 73 | zenodo 25620414 and similar: finite covering designs, no limit density |

Abstracts read for the close ones: arXiv 2606.02135 (other hypergraphs), 2610.18944 (upper bounds on π), 2612.21140, 2611.38695, 2611.25244, zenodo 24864092, 24841251, 24840620,
23605788, 24758320, 25620414. The problem page was read again at the end: the same six submissions. research.luminaryoddities.org: searches "Turán density", "Turán system", "complete hypergraph", "covering design", "hypergraph", "Turan": only Turán inequalities and one
note on stability for graphs. GitHub repository search ("turan hypergraph", "turan density", "turan system", "erdos 712", "covering design turan"): formalisations of the existence of the
limit, tetrahedron and K_5^(3) bounds from the other side, one empty template repository for this problem.

Only the newest 25 DataCite records and 10 OpenAlex records were listed per query, so a hit further down could have been missed for the broad queries.

## Doubts

* Not opened: Giraud 1990, de Caen–Kreher–Wiseman 1988, Sidorenko 1995 and 1997 (publisher pages blocked automated access). A separate referee agent found Construction 4 of the 1997 paper quoted in
  arXiv:0712.2857 (Theorem 9) and arXiv:2204.04568 (Lemma 7.2). Its limit is 0.375, 0.3203, 0.2715 at r = 5, 6, 8, weaker than the older bounds used for comparison. The other constructions of those papers
  remain unchecked; the 1997 paper is open access for a human reader.
* The (6,4) gain (about 0.0001) comes from more colour classes and more parameters than in Sidorenko's example, not from a new idea.
* Both programs for each check were written by the same AI model.

## What was tried

* (7,6): starting from the two-class structure of submission pqma4r, a dynamic-weight local search over isomorphism types with a random graph on all pairs reached 121/512 and the selected types were then
  read as the parity rule in PROOF.md. A third class, split classes and extra bits gave no improvement in a 25-minute run. Other start structures ended at 0.2509 or higher.
* (6,5): ordered structures gave only 5/16. Seven classes with bits inside classes gave the certificate used here; four classes with bits on all pairs gave about 0.3069.
* (6,4): colour classes without random bits stayed near 0.1544. CP-SAT did not improve an 8-class solution of density 0.15470.
* (7,4): 8 or 9 classes gave at least 0.0886; 12 to 18 classes gave 0.0852 to 0.0853.
* (8,4): 12 and 14 classes gave 0.0574 and 0.0562, worse than the 0.053531 of Sidorenko. No result.
* (5,4): the same search reached 5/16 and never went below it.
* (5,3), (6,3): optimising the 13-class template of Ma and Zhao gave no explicit gain in the range tried.
* (9,8): the (5,3) layer was optimised first, ignoring edges inside B, then the (4,4) layer with the (5,3) layer fixed. Four restarts all ended at 7/32 for the (4,4) layer. A joint
  optimisation was not tried and could give less than 6325/32768. Using the graph on A without the shift τ gave (4,4) layers of density 0.32.
* Open: the densities 1/2, 5/16, 121/512 for r = 2, 4, 6 are 1/2, 5/2^4, 121/2^9; no general family for even r was found.

## A check that failed and why

The first version of `sample_test.py` compared the mean density over 40 random hypergraphs with the exact density, using the standard error estimated from the same 40 values. With seed 1 it
rejected the (6,4) certificate (0.1425 with estimated error 0.0014, exact 0.1540; 0 uncovered 6-sets). Cause: the density of a random hypergraph on 12 vertices is skewed, and the estimated
error is too small when the rare dense outcomes are missing (other seeds gave errors of 0.003 to 0.005 and agreed). The exact value was confirmed by a third calculation and by 1.6 million
independent 4-sets in four runs (0.1542, 0.1547, 0.1537, 0.1544, error 0.0006 each). The test now uses independent r-sets and the exact binomial error, with the same seed.

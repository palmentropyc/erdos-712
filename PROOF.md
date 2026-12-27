# Erdős Problem 712: smaller upper bounds for Turán systems (random constructions with parity rules)

## 1. Statement

A Turán (n,k,r)-system is a family of r-subsets of an n-set such that every k-subset contains a member of the family.
T(n,k,r) is the least size of such a family, and t(k,r) = lim T(n,k,r)/C(n,r) = 1 − π(K_k^(r)). The ratio T(n,k,r)/C(n,r)
is non-decreasing in n, so the limit exists. Problem 712 asks for ex_r(n,K_k^r) = C(n,r) − T(n,k,r), at least
asymptotically, for k > r > 2. No value of t(k,r) with k > r > 2 is known. This note does not determine one. It lowers five upper
bounds on t(k,r), that is, it raises five lower bounds on π(K_k^(r)).

| (k,r) | bound proved here | decimal | best earlier bound found | source of the earlier bound |
|---|---|---|---|---|
| (7,6) | **121/512** | 0.236328 | 499/2048 = 0.243652 | [S1] |
| (9,8) | **6325/32768** | 0.193024 | 499/2048 = 0.243652 | [S1] with the lift of Lemma 2 |
| (6,5) | D₅ (section 5) | 0.306545 | 5/16 = 0.3125 | Giraud's t(5,4) ≤ 5/16 [K], with Lemma 2 |
| (7,4) | D₄ (section 5) | 0.085204 | 443/5120 = 0.086524 | [Si], Prop. 6.1 |
| (6,4) | D₄' (section 5) | 0.153999 | 0.154102 | [Si], Example 3.4 |

Every bound holds for all n: T(n,k,r) ≤ D·C(n,r). By Lemma 2, t(r+1,r) ≤ 121/512 for r ≥ 6 and t(r+1,r) ≤ 6325/32768 for r ≥ 8.

**Status of each claim.** (7,6): proved by hand in section 3, and also checked by computer. (9,8): the reduction is by hand, the
covering property is proved by an exhaustive computation over 2·2^28 cases. (6,5), (7,4), (6,4): proved by computation from
explicit certificates. The gain for (6,4) is about 0.0001. No claim of optimality is made for any of them.

## 2. Two lemmas

**Lemma 1 (random model).** Give each vertex of [n] an independent random colour and each pair of vertices independent random
bits, with laws that depend only on the colours of the pair. Let R be a rule that selects or rejects an r-set by the isomorphism
type of the coloured structure on it. Suppose that in every structure on k vertices (of positive probability) at least one r-subset is
selected. If D is the probability that a given r-set is selected, then T(n,k,r) ≤ D·C(n,r) for every n, and t(k,r) ≤ D.

*Proof.* Every outcome gives a Turán (n,k,r)-system. Its expected size is D·C(n,r), so some outcome is no larger. ∎

**Lemma 2 (lift, known).** t(k+1,r+1) ≤ t(k,r).
*Proof.* Order the vertices, take a Turán (n,k,r)-system F and select an (r+1)-set if deleting its least element leaves a member of F.
A (k+1)-set minus its least element contains some member S of F, and S with that least element is selected. If F is random and every r-set is
in F with probability at most D, as in Lemma 1, every (r+1)-set is selected with probability at most D. For a general F apply a random
permutation of the vertices first. ∎

## 3. Theorem 1: t(7,6) ≤ 121/512

**Model.** Put each vertex in A or B with probability 1/2 each, and let e be a uniformly random graph on all pairs (e(x,y) ∈ F_2).
All sums below are in F_2. Let S be a 6-set; its *split* is (|S∩A|,|S∩B|). The rule is symmetric in A and B.

* Split (6,0) or (0,6): selected. Split (5,1) or (1,5): rejected.
* Split (4,2), S∩B = {y,y'}: put c(a) = e(a,y)+e(a,y') for the four a ∈ S∩A. Selected if c is constant, or if c takes each value twice
  and the number of edges of e between the two classes is even. Otherwise rejected. Split (2,4): the same with A and B exchanged.
* Split (3,3), S∩B = {y1,y2,y3}: put v(a) = (e(a,y1)+e(a,y2), e(a,y1)+e(a,y3)) ∈ F_2². Selected if the three vectors v(a) are distinct and the
  number of edges inside S∩A plus the number inside S∩B is odd. Otherwise rejected.

The last rule does not depend on the order of the y's, because another order changes v by an affine bijection of F_2². It is symmetric in A and
B: the vectors v(a1), v(a2), v(a3) are distinct if and only if the 2×2 matrix with entries
e(a_i,y_j)+e(a_1,y_j)+e(a_i,y_1)+e(a_1,y_1) (i,j = 2,3) is nonsingular, and exchanging A and B transposes this matrix.

**Density.** For split (4,2) the four values c(a) are independent uniform bits, independent of the edges inside A, so the probability is
2/16 + (6/16)(1/2) = 5/16. For split (3,3) the v(a) are independent and uniform in F_2², independent of the edges inside A and B, so the
probability is (4·3·2/64)(1/2) = 3/16. Hence

D = (2/64)·1 + (30/64)(5/16) + (20/64)(3/16) = (32 + 150 + 60)/1024 = 121/512.

**Covering.** Let U be a 7-set. By symmetry assume |U∩A| ≥ 4.

*Splits (7,0), (6,1).* U contains a 6-set inside A.

*Split (5,2).* Let U∩B = {y,y'} and define c on the five vertices of U∩A. If some class of c has at least four elements, four of them with y,y'
form a selected set. Otherwise the classes are {a1,a2,a3} and {b1,b2}. Put s_i = e(a_i,b1)+e(a_i,b2). Two of s1,s2,s3 agree, say
s_i = s_j. In the 6-set {a_i,a_j,b1,b2,y,y'} the map c takes each value twice and the number of edges between the classes is s_i+s_j = 0 mod 2, so it is
selected.

*Split (4,3).* Let U∩B = {y1,y2,y3}, and take the four vectors v(a), a ∈ U∩A. The three nonzero linear functionals ℓ on F_2² (first coordinate, second
coordinate, their sum) correspond to the pairs {y1,y2}, {y1,y3}, {y2,y3}: for the pair of ℓ, c = ℓ∘v on the 6-set (U∩A) ∪ pair.

1. At most two distinct values of v. Some ℓ is constant on them, and the 6-set of that ℓ is selected.
2. Four distinct values. Each ℓ splits U∩A into two pairs, and the three splittings are the three perfect matchings of a 4-set. Each of the six pairs
   inside U∩A lies across exactly two of the three splittings, so the three numbers of crossing edges have an even sum and are not all odd. A
   splitting with an even number gives a selected 6-set.
3. Three distinct values: v(a1) = v(a2) = p, v(a3) = q, v(a4) = s. Take the ℓ with ℓ(q) = ℓ(s). Its fibres have two elements, so ℓ(p) ≠ ℓ(q), and ℓ splits
   U∩A into {a1,a2} and {a3,a4}. If the number of crossing edges is even, the 6-set of ℓ is selected. If it is odd, consider the triples
   {a1,a3,a4} and {a2,a3,a4}. On each, v takes three distinct values. Their numbers of inner edges add up to the number of crossing edges mod 2, which is
   odd, so for exactly one of them the number of inner edges plus the number of edges inside {y1,y2,y3} is odd. That triple with
   {y1,y2,y3} is selected. ∎

`code/rule6.py` evaluates this rule on all 8·2^21 labelled two-coloured graphs with 7 vertices (0 uncovered) and recomputes the density. It also
finds that every 7-set contains an odd number of selected 6-sets. This is an observation by computation and is not used. It says that the rejected 6-sets form a
cocycle over F_2 (every 7-set contains an even number of them). Kalai conjectured that for even r the largest K_{r+1}^(r)-free r-graphs are cocycles ([Ka], Conjecture 7.1), and Mackey proved
that 5/16 is optimal among cocycles for r = 4 [Ma]. Submissions bw2uyy and pqma4r have the same odd-count property by construction.

## 4. Theorem 2: t(9,8) ≤ 6325/32768

Same model (two classes, uniform random graph e). Write f for the rule of section 3 as a function of a set of six vertices, a two-colouring of it and the graph on
it. Let S be an 8-set, with |S∩A| ≥ |S∩B| (otherwise exchange A and B).

* Split (8,0): selected. Split (7,1): rejected.
* Split (6,2), S∩B = {y,y'}: selected if f selects the six vertices of S∩A with the colouring c(a) = e(a,y)+e(a,y') and the graph e.
* Split (5,3): let v be as in section 3 and let τ = 1 + (number of edges inside S∩B). Selected if the partition of S∩A into classes of equal v,
  with the graph e+τ on S∩A (complemented if τ = 1), is isomorphic to one of the 110 types listed in `certificates/t9_8.txt` (lines "53").
* Split (4,4): let d_ij = e(a_i,b_j)+e(a_1,b_j)+e(a_i,b_1)+e(a_1,b_1) for i,j = 2,3,4. Selected if (d, e on S∩A, e on S∩B) is, up to reordering the a's, reordering the b's and
  exchanging A and B, one of the 1311 types listed there (lines "44").

**Density.** Selected fractions by split: (8,0): 1; (7,1): 0; (6,2): 121/512, because c is a uniform colouring independent of the graph on S∩A;
(5,3): 176640/2^20 = 345/2048; (4,4): 458752/2^21 = 7/32 (both counted by the programs). Hence

D = [2·1 + 56·(121/512) + 112·(345/2048) + 70·(7/32)]/256 = 6325/32768.

**Covering.** Let U be a 9-set with |U∩A| > |U∩B|. Splits (9,0) and (8,1) contain an (8,0)-set. For (7,2) apply Theorem 1 to the seven vertices of U∩A with
the colouring c and the graph e: some six of them are selected by f, and with y,y' they form a selected 8-set. For (6,3) and (5,4) the
programs go through all cases:

* (6,3): v on six vertices (4^6), the graph on them (2^15) and the parity of the edges inside B (2): 2^28 cases, 0 uncovered.
* (5,4): the bipartite graph modulo adding a function of a and a function of b (2^12), the graph on five vertices (2^10) and on four (2^6): 2^28 cases, 0 uncovered.

This reduction loses nothing. All rules depend on the bipartite part of e only through sums e(a,b)+e(a',b)+e(a,b')+e(a',b'); for the (6,2) rule this uses that f does not change when
its two colours are exchanged, since c is then needed only up to a constant. In (6,3) the edges inside B enter only through their parity τ, because the (6,2) rule ignores the edge yy'.
`verify8.cpp` goes through all cases; `verify8b.py` treats (6,3) once per partition of the six vertices into classes of equal v (187 partitions, 12,255,232 patterns), as only the partition matters. ∎

## 5. Theorem 3: (6,5), (7,4), (6,4)

The files `certificates/t6_5.json`, `t7_4.json` and `t6_4.json` each contain: the number of colours, their rational probabilities p, for some colour pairs the probability of a
random bit on that pair (pairs not listed have bit 0), and the list of selected types (colours and bits of an r-set). The verifiers check that every
k-vertex pattern of positive probability contains a selected r-subset, and compute D as an exact rational number. Lemma 1 gives the bounds

* t(6,5) ≤ D₅ = 4789752399028944554090416084263077456072175987564463/15625000000000000000000000000000000000000000000000000 < 0.306545 (8 colours, 10439 types);
* t(7,4) ≤ D₄ = 426018730582083/5000000000000000 < 0.085204 (14 colours, 315 types);
* t(6,4) ≤ D₄' = 3849969980505450011879550510431/25000000000000000000000000000000 < 0.153999 (18 colours, 2124 types).

The certificates came from a local search (`code/search`), which is not part of the proof.

## 6. Verification

| object | program 1 | program 2 | program 3 (sampled hypergraphs, evidence only) |
|---|---|---|---|
| Theorem 1 | `rule6.py` (the rule as written above) | `verify.py` and `verify2.cpp` on `t7_6.json` | `sample_test.py` |
| Theorem 2 | `verify8.cpp` | `verify8b.py` | `sample8.py` |
| Theorem 3 | `verify.py` (tables over all patterns, numpy) | `verify2.cpp` (vertex-by-vertex search, GMP rationals) | `sample_test.py` |

Programs 1 and 2 were written separately and use different methods, but by the same author (an AI model). `run_all.sh` also removes one selected type from each certificate and requires both
programs to reject it, and feeds them two invalid colour laws (a negative probability; a sum different from 1), which must be rejected too. `rule6.py` also checks that the rule of section 3 selects exactly the types of `t7_6.json`.

## 7. What is not ours, and limits

* The random-model method is standard: it appears in [K], [Si], [P], and with colours and random bits in Ma and Zhao [MZ]. Splits into two classes with a parity condition go back to
  Giraud and to de Caen, Kreher and Wiseman, who proved t(2s+1,2s) ≤ 1/4 + 2^(−2s) (quoted from [K]). That gives 17/64 for (7,6) and 65/256 for (9,8). For (7,6) submission bw2uyy (0.257396) came between 17/64 and [S1].
* The papers of Giraud (1990) and de Caen–Kreher–Wiseman (1988) and Sidorenko's 1995 survey could not be opened. Their bounds are quoted from [K], [Si], [P] and [S97].
* [S97] was read in full after the first version of this text (27 December 2026). It contains none of the five bounds and nothing smaller. It states t(2s+1,2s) ≤ 1/4 + 2^(−2s) as its
  inequality (11) and says that this gives the best known estimate for t(5,4) and t(7,6), that is, 5/16 and 17/64. For t(9,8) it says that (11) "already can be improved", but gives no value.
  Its own bound t(r+1,r) ≤ (1+o(1)) ln r/(2r) is asymptotic. We evaluated its constructions at our parameters: Construction 4 gives 0.375, 0.3203 and 0.2715 for r = 5, 6, 8 (two classes each
  time), Construction 1 gives 0.3125 and 0.2735 for r = 6, 8, Construction 3 is weaker, and the lifting inequality t(k,r) ≤ t(k−1,r−1) leaves 5/16, 17/64 and 65/256 for (6,5), (7,6) and (9,8).
  For r = 4 its general inequalities give t(7,4) ≤ 1/8 and t(6,4) ≤ 27/125. All of these are larger than the bounds proved here. Construction 4 is also quoted in [HSR] (Theorem 9) and [BG] (Lemma 7.2).
* Table I of [HS] lists 5/16 and 17/64 as the known upper bounds for r = 5 and 6, and [K] names only the bound of de Caen, Kreher and Wiseman and that of Kim and Roush, (1+2 ln r)/r, as effective
  for small r. The constructions in the 1995 survey were not checked by us.
* Lower bounds are far away: for example t(6,5) ≥ 0.23436693 [E], and t(7,6) ≥ 1/6, t(9,8) ≥ 1/8 by the general bound t(r+1,r) ≥ 1/r.

## References (all opened, unless said otherwise above)

* [S1] Submission pqma4r on https://erdosproblemaday.com/problem/712 (t(7,6) ≤ 499/2048, verified there).
* [K] P. Keevash, Hypergraph Turán problems (survey, 2011), section 9.
* [Si] A. Sidorenko, On Turán numbers of the complete 4-graphs, https://arxiv.org/abs/2009.12955
* [S97] A. Sidorenko, Upper bounds for Turán numbers, J. Combin. Theory Ser. A 77 (1997) 134–147, https://doi.org/10.1006/jcta.1996.2739
* [P] O. Pikhurko, Constructions of Turán systems that are tight up to a multiplicative constant, https://arxiv.org/abs/2406.07443
* [GKPW] Gao, Kuang, Pikhurko, Wang, https://arxiv.org/abs/2608.23967 (t(r+1,r) ≤ 2/(1+⌊(r+1)/2⌋), weaker at these r).
* [MZ] Ma, Zhao, Turán's conjecture for complete 3-uniform hypergraphs is false, https://arxiv.org/abs/2612.29241
* [HSR] J. Han, P. H. Siegel, R. M. Roth, https://arxiv.org/abs/0712.2857, and [HS] J. Han, P. H. Siegel, https://arxiv.org/abs/cs/0511056 (stopping redundancy of MDS codes; both quote bounds on t(r+1,r)).
* [BG] A. Basit, D. Galvin, https://arxiv.org/abs/2204.04568, section 7.4 (Sidorenko's improvement of the Frankl–Rödl construction).
* [Ka] G. Kalai, Some old and new problems in combinatorial geometry I, https://arxiv.org/abs/1505.04952, section 7.1.
* [Ma] J. Mackey, Even quartets and the maximum density of a simplicial 3-cocycle, https://arxiv.org/abs/2611.32833
* [E] L. Eriksson, https://doi.org/10.5281/zenodo.24864092 (lower bound for t(6,5); its Open Problem 7.2 asks for better constructive upper bounds).
* [M] B. Mérola Corrêa, Turán densities of complete 4-graphs, https://doi.org/10.5281/zenodo.23605788 (Table 1 still lists the bounds of [Si] for (6,4) and (7,4)).

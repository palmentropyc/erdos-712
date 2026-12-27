**Statement.** Problem 712 asks for ex_r(n,K_k^r), at least asymptotically, for k > r > 2. Write t(k,r) = 1 − π(K_k^(r)), the limiting least density of an r-graph such that every k-set of vertices contains an edge (a Turán (n,k,r)-system). This is a partial result: smaller upper bounds on t(k,r), that is, larger lower bounds on π(K_k^(r)), in five cases. No exact value is determined and the problem stays open.

**Known.** t(7,6) ≤ 499/2048 (submission pqma4r here; before it 0.257396, submission bw2uyy, and 17/64, de Caen, Kreher and Wiseman). By lifting, 499/2048 was also the best bound we found for t(9,8); the 1988 family gives 65/256 there. t(6,5) ≤ 5/16 by lifting Giraud's t(5,4) ≤ 5/16. t(7,4) ≤ 443/5120 and t(6,4) < 0.154102 (Sidorenko, arXiv:2009.12955).

**Result.** For all n, T(n,k,r) ≤ D·C(n,r) with

- (7,6): D = 121/512 = 0.236328 (was 0.243652). Proved by hand. So π(K_7^(6)) ≥ 391/512, and t(r+1,r) ≤ 121/512 for all r ≥ 6.
- (9,8): D = 6325/32768 = 0.193024 (was 0.243652). Covering checked exhaustively by computer.
- (6,5): D < 0.306545 (was 0.3125). Computer-checked certificate.
- (7,4): D < 0.085204 (was 0.086524). Computer-checked certificate.
- (6,4): D < 0.153999 (was 0.154102). Computer-checked certificate; the gain is only about 0.0001.

**Method.** Colour the vertices at random, put random bits on the pairs, and select an r-set by the isomorphism type of what is seen on it, so that every k-set must contain a selected r-set. For (7,6): put each vertex in A or B with probability 1/2 and take a uniform random graph e on all pairs. A 6-set S is selected as follows.

- Split (6,0): always. Split (5,1): never.
- Split (4,2) with y, y' in B: colour a in A by c(a) = e(a,y)+e(a,y') mod 2. Select if c is constant, or if c is 2–2 and an even number of edges join the two colour classes.
- Split (3,3): put v(a) = (e(a,y1)+e(a,y2), e(a,y1)+e(a,y3)). Select if the three vectors are distinct and the number of edges inside the two triples is odd in total.
- Splits (2,4), (1,5), (0,6): exchange A and B.

The selected fractions are 1, 0, 5/16, 3/16, so D = (2 + 30·5/16 + 20·3/16)/64 = 121/512. Covering a 7-set of split (5,2): if c has no class of size at least 4 it is 3–2, two of the three vertices have the same parity of edges to the pair, and those four vertices with y, y' are selected. Split (4,3): the three pairs in B give the three nonzero linear functionals on v. If v takes at most two values, one functional is constant. If four values, the functionals give the three perfect matchings of the four vertices, whose crossing-edge counts have even sum, so one is even. If three values, one functional splits the four vertices 2–2, separating the repeated value from the other two; if its crossing count is odd, exactly one of two triples has the right parity. Full proof in PROOF.md.

For (9,8) the same model is used: split (8,0) is always selected, which covers (9,0) and (8,1), and (7,1) never; the (6,2) layer applies the rule above to the derived colouring, and the (5,3) and (4,4) layers are given by lists of 110 and 1311 types. (7,2) follows from the (7,6) theorem; (6,3) and (5,4) are exhaustive checks of 2^28 cases each (the second program reduces (6,3) by symmetry).

**How to check.** `./run_all.sh` (about 1 minute with JOBS=7, 3.5 minutes serial; python3 with numpy, a C++17 compiler, GMP). Each result is checked by two separately written programs with exact arithmetic. For every certificate, a copy with one selected type removed must be rejected by both programs, and so must invalid colour laws. The (7,6) rule is also tested as written above on all 2-coloured graphs with 7 vertices.

**What is not ours.** The random-model method, two-class parity constructions (Giraud; de Caen, Kreher and Wiseman) and coloured random bits (Ma and Zhao, arXiv:2612.29241) are prior work, and so is the lift t(k+1,r+1) ≤ t(k,r).

**Status.** Partial result. Limits: the original papers of Giraud (1990), de Caen, Kreher and Wiseman (1988) and Sidorenko (1995, 1997) were not accessible, so their bounds are quoted from later papers. Sidorenko's 1997 Construction 4, as quoted in arXiv:0712.2857, gives 0.375, 0.3203 and 0.2715 at r = 5, 6, 8, which is weaker; his other constructions were not checked. No optimality is claimed. Claude Opus 5.6 in Claude Code wrote proof, code and text at the request of Daniel Seijo; no human mathematician has checked it.

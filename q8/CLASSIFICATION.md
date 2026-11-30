# Forty-word local identifying codes in the eight-cube

Research note, 30 November 2026. The two labelled counts are 645,120 for the class with no isolated codeword and 26,880 for the class with sixteen. Their sum is 672,000. Equivalence means coordinate permutations and translations of the binary cube. The order of this group is 10,321,920. The two stabilizer orders are 16 and 384.

The earlier parity-cover audit proves the optimum is 40. It also supplies the complete list of the 8,807 full parity covers of sizes 16 through 21 up to isometry. Earlier work classifies the two endpoints, excludes one isolate and excludes 8 through 15, with at most 16 possible. The new result below excludes 2 through 7. The sixteen-isolate orbit contains Duong's published construction. See [Duong's archived construction](https://doi.org/10.5281/zenodo.24335625).

## The two parity halves

Write a code as the union of an even half P and an odd half Q. Let S be the isolated words in P, and let T be the isolated words in Q. The holes of P are exactly T. Every vertex outside the code is dominated and any codeword without an open neighbor is isolated. Every word of S is redundant in P. Indeed, each odd neighbor of an isolated word x must have a second neighbor in P to distinguish it from x.

Write c(U) for the least number of opposite-parity open neighborhoods whose union contains U. A half P extends to a full parity cover of size at most L exactly if |P|+c(T) is at most L. Added centers can be chosen outside P since a center in P meets no hole.

## Exhausting extendible halves

Choose a smallest full completion F of P. Every word of F outside P has a private neighbor in F. Deleting all subsets of these initially nonredundant words therefore exhausts the possibilities, up to the cube isometries used in the full-cover list. At each face determine its holes T and choose the prescribed S from its redundant words. Stop a branch once there are more than seven holes. A half with at most seven holes has size at least 16.

For a fixed face P and root set S, the opposite half must contain T and avoid the neighborhood of S. Every even vertex x outside S needs an odd neighbor. For each edge xy whose odd endpoint has no P neighbor other than possibly x, the odd half must meet N(x) outside y. These are the exact edge-separation conditions, since the symmetric difference of the two closed neighborhoods splits into N(y) outside x and N(x) outside y. For each of the 240 partitions of the odd vertices into 16 open neighborhoods of an extended Hamming code, add the least number of additional words required in each bin to the number of forced words |T|. Reject if this exceeds 40−|P|. The local minimum is exact for the bin. Try zero or one additional word, then observe that any pair of distinct available words meets every local edge clause.

For completions of size at most 21, the following triples (|P|,|S|,|T|) survive. Multiplicities below count occurrences in the chosen representatives and their faces.

| Isolates | Surviving triples and multiplicities |
|---|---|
| 2 | (19,0,2) × 347, (20,0,2) × 1,388, (21,2,0) × 299 |
| 3 | (19,0,3) × 59, (20,0,3) × 307, (20,1,2) × 351 |
| 4 | (19,0,4) × 161, (20,0,4) × 505 |
| 5 | (20,0,5) × 101, (20,1,4) × 231 |
| 6 | (19,0,6) × 60 |
| 7 | none |

In every surviving triple, c(S) is at most 21−(40−|P|), so the other half would also occur. For 3 through 7 no reciprocal triple exists. Thus neither half of a prospective solution in that range extends to 21. For 3 isolates the two completion sizes sum to at most 43, giving an immediate contradiction.

For 2 isolates some half extends to 21 since the two sizes sum to at most 42. Only 19+21 can pair. Every hole pair on the 19 side is at distance two. Set the pair to {0,3}. Using the single-neighbor completion of the distance-two hole pair gives 28 normalized 19-side representatives and 82 normalized 21-side representatives. The pair stabilizer consists of the two permutations of its differing coordinates, all 720 permutations of the others, and the translations by 0 or 3. Testing all 6,612,480 relative positions gives zero solutions. One implementation tests private incidence edges. A second, more redundant face enumeration yields 264 normalized 19-side representatives. It constructs failure masks directly from the 1,024 closed-neighborhood symmetric differences and finds zero solutions in 62,346,240 relative placements.

## The step from 21 to 22

If a half with S nonempty extends to 22, its completion still contains a redundant word. The choice of that word in S proves redundancy persists under extension. All full 22-covers with at least one redundant word arise by adding one vertex to a full 21-cover. The 8,236 representatives at size 21 have 107 possible additions each. This gives 881,252 labelled inputs with repetitions up to isometry, or 150,031 distinct isometry types of full covers. Run the face and local-bin tests for 4 through 7 isolates, also requiring both halves to fail extension to 21. Zero candidates pass. The independent implementation uses the entire list of 881,252 additions without quotienting by isometry. It checked 29,125,335 faces and 10,970,236 rooted candidates after the extension tests.

Consequently any half carrying at least one isolate in a putative 4–7 case must have minimum full completion size at least 23.

## Isolates on both parities

Here |P|+c(T) and |Q|+c(S) are both at least 23, so c(S)+c(T) is at least 6. The total number of words in S and T is at most 7. Hence for each X among S and T the nonnegative saving |X|−c(X) is zero or one, with sum at most one.

If the saving is zero, every pair in X has disjoint neighborhoods. If the saving is one, the distance-two graph on X has no two disjoint edges, and has no triangle. Indeed, three pairwise distance-two words of the same parity have a common neighbor. Translate one to zero and use the common coordinate of the two weight-two supports. Either a triangle or two vertex-disjoint edges would save two centers. Thus the nontrivial edges, if present, form a star.

At least c(X) words of X can now be removed while preserving the holes of that parity half. In the disjoint case remove them all. In the star case retain the center and remove the other |X|−1. A vertex solely covered by isolates before deletion had to have at least two such neighbors by edge separation. Such a pair must contain the retained star center. All other covered vertices have a retained nonisolated neighbor.

Choose the parity with more isolates. Its size is at most 17+c(X), since the opposite half needs a completion of size at least 23. Delete c(X) words as above. This produces a half of size at most 17 with exactly one, two, or three holes. Such a half extends to a full cover of size at most 20 by filling every hole individually. The complete 16–20 catalogue yields zero such faces.

## All isolates on one parity

The half containing the isolates is full and has size at least 23. The other half has size 16 or 17 and has exactly the prescribed holes. Its own words are all nonisolated. Enumerate all such 16- or 17-word halves with up to seven holes as follows.

For k centers covering 128−t sites, total overlap counted with multiplicity beyond the first is 8k−128+t. Take a maximal subset whose open neighborhoods are disjoint. Each further center is at distance two from a selected packing center and overlaps a selected neighborhood in two sites. If the packing has size m then 2(k−m) is at most 8k−128+t. Thus m is at least 13 when k=16 and at least 10 when k=17. Generate all distance-at-least-four packings up to size 16 by adjoining one word and quotienting by cube isometries. The orbit counts at sizes 10 through 16 are 33, 13, 9, 3, 2, 1, 1. Add words meeting one of the original packing neighborhoods, charging at least two units of overlap for each remaining word. Every k-word candidate arises from at least one such maximal packing. This produces 33 and 4,148 occurrences respectively, including repeated templates. The same local-bin test rejects all occurrences with 3–7 holes. A second 16-word calculation starts from all 13-packings without a maximality restriction and rejects all relevant extensions.

Together these arguments exclude every intermediate count from 2 through 7.

## Independent exclusion of 8, 9 and 10 isolates

The same face tests give zero survivors for completions of size at most 21 and zero for a rooted size-22 completion when 8–10 words are isolated. Here the search includes halves of size 15, since 15 words can cover 120 sites. If all isolates lie in one parity, the other half therefore has size 15, 16 or 17. Repeat the maximal-packing enumeration with overlap budget 8k−128+10 and with the actual number of holes between eight and ten. All cases fail the Hamming-bin bound.

For a mixed split with isolate shapes X,Y and total m, write f(X) for the number of vertices seeing at least two members of X. The union of the closed neighborhoods of a connected non-singleton code component of size h is at most 6h+4. Start with an edge, whose closed territory has size 16, and add each later vertex along a connected ordering. Its first two edges form a square with at least three previously covered sites in its closed ball. Such a component has at least three words because an isolated edge has equal signatures at its endpoints. Outside all component neighborhoods and the m isolated words themselves, a site needs at least two isolated neighbors. Consequently f(X)+f(Y) is at least 256−6(40−m)−4 floor((40−m)/3)−m. Both halves require completion size at least 23, so also c(X)+c(Y) is at least 6.

For each shape X compute a(X), the largest number of its words that can be removed without deleting *all* members of any original neighborhood hitting X at least twice. Such a removal preserves exactly the holes of its parity half by redundancy at every singly covered site. Exhaust the isolate shapes of sizes up to seven by verifying distinct canonical forms and the labelled orbit mass at each size. Larger shapes in a mixed split have size eight or nine. To find every qualifying larger shape, extend the seven-subsets with sufficient double coverage. In a uniformly random seven-subset of a t-set, the probability of retaining a specified pair is 42/[t(t−1)], so this pruning is exhaustive. Testing the two inequalities on pairs of shape invariants removes every split at eight and nine. At ten the survivors have a one-word smaller isolate set and satisfy a(X)≥c(X) on the other side. Removing a(X) from that side gives a half of size at most 17 with exactly one hole, already excluded. This gives an independent verification of the earlier 8–10 results without invoking a SAT decision.

## Reproducibility

The 16–21 catalogue is `q8-16-21-sources.txt` (SHA-256 `7fffb42ed55c909e9e0aa04a36e1ac0d6651e2d8a6df409b45f892ff4101294b`). The small-face implementation is `face_cases.cpp`. `replay_faces.cpp` independently constructs edge clauses and uses unquotiented parents at size 22. `replay_two.cpp` tests the distance-two join directly. `packing16.cpp` also handles size 17 and can link to the bundled independent isometry routine through `packing_canon.cpp`. The earlier optimum, endpoint and larger-isolate arguments are separate dependencies of the full classification. The new 2–7 computations use integer arithmetic, exhaustive enumeration and isometries.


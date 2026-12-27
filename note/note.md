# Dominating queens on a toroidal chessboard of prime side

Working note, 25 December 2026; section 4 extended on 27 December 2026 (p = 59, 67 and 71). Not peer reviewed; no external human review. Text, proofs, programs and Lean code written by Claude Opus 5.6 (Anthropic); direction by Valentin Strach.

## 1. The problem and what was known

Rows, columns and both families of diagonals of an n × n chessboard are read modulo n. A queen at (a, b) dominates the squares (x, y) with x = a, y = b, x − y = a − b or x + y = a + b, its own square included. Let γ(n) be the least number of queens that dominate all n² squares (OEIS A279402).

- Burger, Cockayne and Mynhardt [1] proved γ(n) ≥ n/3. Burger and Mynhardt [2] and Mynhardt [3] gave the values or bounds for sides divisible by 3 and upper bounds in other cases. In 2003, n/3 was described as the best general lower bound [3].
- A279402 lists γ(n) up to n = 22.
- drdedge [4] proved γ(23) = 12 in Lean on 25 December 2026. That result is not ours. We recompiled the proof, and the present work started from reading it.

## 2. The lower bound

**Theorem 1.** If p is prime and p ≡ 1 (mod 4), then γ(p) ≥ (p + 1)/2.

*Proof.* Let h = (p − 1)/2, which is even, and suppose that h queens dominate the board. They occupy at most h rows, h columns, h diagonals x − y = const and h diagonals x + y = const. Add lines if necessary, to get exactly h values r_i, c_i, a_i and b_i in each family. Over the field with p elements, put

F(x, y) = ∏ (x − r_i) · ∏ (y − c_i) · ∏ (x − y − a_i) · ∏ (x + y − b_i).

Every square is dominated, so F vanishes at every point, and the sum of its values is 0.

The sum of x^m over all x modulo p is 0 for 0 ≤ m < p − 1 and −1 for m = p − 1. As F has degree 4h = 2(p − 1), the only monomial of F whose sum over the plane can be nonzero is x^(p−1) y^(p−1): in any other monomial, one exponent is less than p − 1. So the sum of the values of F is the coefficient of x^(p−1) y^(p−1) in F.

This coefficient has top degree, so it does not depend on the chosen lines. It is the coefficient of x^(2h) y^(2h) in x^h y^h (x² − y²)^h, that is (−1)^(h/2) · C(h, h/2). The binomial coefficient divides h!, and h < p, so it is not divisible by p. This is a contradiction. QED

The Lean proof uses the same polynomial and concludes with the combinatorial Nullstellensatz of Mathlib instead of the sum over the plane.

For p ≡ 3 (mod 4), h is odd, the coefficient is 0 and the argument gives nothing. The bound itself can fail: γ(11) = 5 = (11 − 1)/2.

## 3. Two exact values

**Corollary 2.** γ(29) = 15 and γ(41) = 21.

*Proof.* Theorem 1 gives the lower bounds. For n = 29, take (0, 0), the seven queens (14, 12), (12, 26), (6, 15), (9, 6), (5, 22), (3, 9), (7, 28) and their opposites (−x, −y). For n = 41, take the 21 queens listed in `ToroidalQueens/LowerBound.lean`. Lean checks every square; so does `code/check_placements.py`. QED

For p = 5, 13 and 17 the bound is attained too, by the known values 3, 7 and 9. For p = 37 we found no placement of 19 queens; this proves nothing.

## 4. Primes p ≡ 3 (mod 4): computation only

drdedge's proof for 23 goes further than the vanishing of one coefficient. We applied the same method to other primes. This section is not formalised, and the reduction is only sketched.

Suppose that h = (p − 1)/2 queens dominate. Multiplying F by monomials of degree d ≥ 1 gives further sums equal to 0. After a translation they force, when suitable matrices modulo p have full rank, that the occupied rows and columns have the same labels, that both families of diagonals have the same labels, and that both sets are stable under x ↦ −x. `code/coefficients.py` checks these ranks for the primes used here. The empty rows are then ±U and the empty diagonals ±V, where U and V are subsets of {1, …, h} with (h + 1)/2 elements, and:

- the identity (x − y)² + (x + y)² = 2x² + 2y², summed over the queens, gives Σ v² ≡ 2 Σ u² (mod p);
- for a < b in U, the labels |a − b| and |a + b| (reduced to {1, …, h}) are not both in V; otherwise the square (a, b) is not dominated.

A finite search finds no such pair (U, V) for p = 7, 19, 23, 31, 43 and 47. So (p − 1)/2 queens are not enough for these primes. With the placement of 16 queens in `code/check_placements.py`, γ(31) = 16.

For p = 7, 19, 23 and 31 a second program, without reduction by symmetry, agrees.

*Added on 27 December 2026.* The search also finds no pair for p = 67 and 71, and `code/pairs_second.cpp`, a separate program, agrees for p = 23 to 71. For p = 59 two classes remain, each with one V:

- U = {3, …, 17}, V = {14, …, 19} ∪ {21, …, 29};
- U = {7, 8, 9} ∪ {11, …, 22}, V = {3, …, 17}.

The map (x, y) ↦ (x − y, x + y) sends the second case to the first one. In the first case the occupied rows and columns are 0, ±1, ±2, ±18, …, ±29 and the occupied diagonals 0, ±1, …, ±13, ±20. The h queens have distinct rows, columns and diagonals. A queen with one coordinate in {0, ±1, ±2} and the other outside must be (0, ±20) or (±20, 0); one of each kind would then be needed, and two of their diagonals would coincide. So five queens have both coordinates in {0, ±1, ±2} and 24 have both in {18, …, 41}. Measure these 24 from the centre 59/2. All differences and sums of coordinates are then integers between −23 and 23, so the identity (x − y)² + (x + y)² = 2x² + 2y² can be summed over the integers: the left side is 4876 and the right side 4640. This is a contradiction, so 29 queens are not enough for p = 59.

## 5. Limits

- Only Theorem 1 and Corollary 2 are formalised.
- Prior work: on 25 December 2026 we searched Zenodo, DataCite, Hexagon, GitHub titles, OEIS and the web, and looked through references [1] to [3] for lower bounds. We found neither Theorem 1 nor the values for 29, 31 and 41 (searched again on 27 December 2026, with the same outcome). This does not prove that they are new, and we do not claim priority.
- Open, to our knowledge: is γ(25) equal to 12 or 13?

## References

1. A. P. Burger, E. J. Cockayne and C. M. Mynhardt, Queens graphs for chessboards on the torus, Australasian Journal of Combinatorics 24 (2001), 231–246.
2. A. P. Burger and C. M. Mynhardt, The domination number of the toroidal queens graph of size 3k × 3k, Australasian Journal of Combinatorics 28 (2003), 137–148.
3. C. M. Mynhardt, Upper bounds for the domination numbers of toroidal queens graphs, Discussiones Mathematicae Graph Theory 23 (2003), 163–175.
4. drdedge, Lean proof that γ(23) = 12, Left to Solve, https://github.com/lefttosolve2/open-math-agents/pull/364462, 25 December 2026.
5. OEIS Foundation, Sequence A279402, https://oeis.org/A279402.

# Queens on a chessboard without edges

Glue opposite edges of an n × n chessboard, so that rows, columns and diagonals wrap around. How many queens are needed so that every square is occupied or attacked? The least number γ(n) is [OEIS A279402](https://oeis.org/A279402).

**Theorem.** If p is prime and p ≡ 1 (mod 4), then γ(p) ≥ (p + 1)/2. In particular γ(29) = 15 and γ(41) = 21.

The three Lean theorems are registered with Palomar ([PALOMAR-2027-01-01-000093](https://palomar-registry.org/entry?id=PALOMAR-2027-01-01-000093&version=1), commit 998eda7); this is a mechanical check, not a human review. Preprint: [alphaXiv 2612.toroidal-queens](https://www.alphaxiv.org/abs/2612.toroidal-queens) (DOI 10.83249/y2qg-ft90, AI Track, not peer reviewed).

Not peer reviewed. No external human review, and no review of the Lean statements by a separate AI system so far. We found this bound and these values nowhere else, which does not prove that they are new.

| Result | Support | Where |
|---|---|---|
| γ(p) ≥ (p + 1)/2 for p prime, p ≡ 1 (mod 4) | short proof, Lean `lower_bound` | `note/note.md`, `ToroidalQueens/LowerBound.lean` |
| γ(29) = 15 | Lean `gamma_29` | same |
| γ(41) = 21 | Lean `gamma_41` | same |
| (p − 1)/2 queens are not enough for p = 31, 43, 47, 59, 67, 71; γ(31) = 16 | computation, by the method of drdedge; not in Lean | `note/note.md` section 4, `code/` |

**Not ours:** γ(23) = 12 was proved in Lean by drdedge ([Left to Solve, pull request 364462](https://github.com/lefttosolve2/open-math-agents/pull/364462), merged on 25 December 2026). This work started from reading that proof. It is neither used nor reproved here.

**Open, to our knowledge:** can 12 queens cover the 25 × 25 torus? A placement of 13 queens is in `code/check_placements.py`.

## Build

```
lake exe cache get
lake build
```

`Challenge.lean` states the three theorems with `sorry`, as the Palomar comparison requires; `Solution.lean` gathers their proofs, and there is no other `sorry`.

Lean 4.36.0, Mathlib v4.36.0. Axioms: propext, Classical.choice, Quot.sound (`lake_build_axioms.txt`). The definitions `Attacks`, `IsDominating` and `gamma` are in `ToroidalQueens/Basic.lean`; a queen dominates its own square.

## Programs

- `python3 code/check_placements.py`: checks the placements for n = 23, 25, 29, 31 and 41, square by square.
- `python3 code/coefficients.py`: the coefficients modulo p used in the proof and in section 4 of the note.
- `code/pairs.cpp` and `code/pairs.py`: two different programs for the finite search of section 4. Both cover p = 7, 19, 23 and 31; only the first one covers 43 and 47.
- `code/pairs_all.cpp` and `code/pairs_second.cpp` (added on 27 December 2026, after version 1.0.0): the same search with every V listed, and a separate program without class representatives. They agree for p = 23 to 71; p = 59 leaves two classes, excluded by hand in the note.
- `code/ranks_second.py`: a second program for the ranks modulo p used in section 4.

## Contributions

Valentin Strach directed the work and decided what to publish. Claude Opus 5.6 (Anthropic) found the argument and wrote the proofs, the programs, the Lean code and the texts. The case n = 23 and the method for p ≡ 3 (mod 4) are due to drdedge.

Archived version 1.0.0: [doi.org/10.5281/zenodo.25636309](https://doi.org/10.5281/zenodo.25636309). An article in French, with an interactive board: [progresser-en-maths.com](https://progresser-en-maths.com/dames-echiquier-torique/). Licence: Apache 2.0.

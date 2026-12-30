# Erdős #124 — exact T₄(D) completing the σ(D) ≥ 1.06 layer of minimal four-base sets

**Outcome class: finite exact partial result.** This package does not solve
Erdős Problem #124 in general and claims no prize eligibility (#124 carries
no prize in the teorth catalogue). It determines six exact thresholds that,
together with three previously published values, complete the layer of
minimal four-base sets with σ(D) ≥ 1.06 at starting exponent k = 4.

## Statement (Burr–Erdős–Graham–Li form)

For a finite set D of integers ≥ 3 and k ≥ 1, let P_k(D) be the **multiset**
of powers d^e with d ∈ D, e ≥ k (equal values arising from different bases
count separately; each pair (d, e) is used at most once). An integer is
*representable* if it is a subset sum of P_k(D). T_k(D) is the largest
non-representable integer, when it exists. Write
σ(D) = Σ_{d∈D} 1/(d−1) and C_k(D) = Σ_{d∈D} d^k/(d−1).
The Burr–Erdős–Graham–Li conjecture (Acta Arith. 77, 1996) states that
σ(D) ≥ 1 and gcd(D) = 1 imply T_k(D) is finite for every k ≥ 1. (A general
proof for the positive-cutoff case has been claimed in Lean in December
2026 — Elias, certified at conjectures.io 2026-12-16 — but it gives no
explicit thresholds; the finite exact values below are independent of it.)

D is a *minimal four-base set* if |D| = 4, σ(D) ≥ 1, and every proper
subset has σ < 1. There are exactly 91 such sets (re-enumerated here by
`enumerate_sets.py`), six with σ = 1. Exactly nine have σ ≥ 1.06.

## Result

New exact values (this package, k = 4):

| D | σ(D) | T₄(D) |
|---|---|---:|
| {3,4,8,9} | 185/168 | 1,159,522,641 |
| {3,4,8,10} | 137/126 | 110,408,048 |
| {3,4,8,11} | 113/105 | 145,817,563 |
| {3,5,6,9} | 43/40 | 1,187,389,234 |
| {3,4,9,10} | 77/72 | 831,744,614 |
| {3,4,8,12} | 493/462 | 183,800,401 |

Previously known values in the same layer (N. F. Martini,
`rolottr/erdos-124-4base-thresholds`, 2026-12-24): T₄({3,5,6,7}) =
10,058,142; T₄({3,5,6,8}) = 18,181,037; T₄({3,5,6,10}) = 59,479,358.

Hence T₄(D) is now known for **all nine** minimal four-base sets with
σ(D) ≥ 1.06, and the maximum over this layer is
T₄({3,5,6,9}) = 1,187,389,234.

Certificates (m, S_m, A₀ per set) are in `results.json`.

## Prior state (see NOVELTY.md for the search record)

- Three bases {3,4,5}, {3,4,6}, {3,4,7}: T_k for k ≤ 4 (backlands420,
  EPAD submission pfzbym, VERIFIED 2026-12-24).
- Four bases, k = 1: all 91 minimal sets, T₁ ≤ 879, unique extremal set
  {3,4,9,12} (Iban Ameztoy, EPAD va8fx0, VERIFIED 2026-12-26, with Lean).
- Four bases, k = 2, 3: all 91 minimal sets (Juan Beltran, EPAD nhjea6,
  PARTIAL 2026-12-27; 12 values spot-checked by the reviewers).
- Four bases, k = 2, 3, 4: the 19 minimal sets avoiding base 4 with
  pairwise multiplicatively independent bases (Martini, 2026-12-24),
  which include the three σ ≥ 1.06 sets listed above. The other six
  σ ≥ 1.06 sets contain base 4 or a multiplicative dependence
  ({3,5,6,9}: 9 = 3²) and had no public T₄ value that we could find.

## Method and proof

Order P_k(D) as a₁ ≤ a₂ ≤ … and put S_r = a₁ + … + a_r. All six sets have
σ > 1, so only the elementary Graham-type tail is needed; no
Baker–Wüstholz/Ellison input. (The σ = 1 sets are excluded from this claim.)

**Lemma 1 (prefix bound).** For X ≥ 1, the sum of the elements of P_k(D)
that are < X is at least σX − C_k.
*Proof.* For each d, if d^e is the largest power of d below X (e ≥ k; if
none, the bound below is ≤ 0 and trivial), the powers of d below X sum to
(d^{e+1} − d^k)/(d−1) ≥ (X − d^k)/(d−1) since d^{e+1} ≥ X. Sum over d. ∎

**Lemma 2 (Graham induction).** Let M ≥ 2 and m ≥ 1. Suppose every integer
in [M, S_m − M] is a subset sum of {a₁,…,a_m}, and a_{r+1} ≤ S_r − 2M + 1
for every r ≥ m. Then every integer ≥ M is representable.
*Proof.* Induction on r ≥ m: if [M, S_r − M] is covered by subset sums of
the first r elements, then also [a_{r+1}+M, S_{r+1}−M] is covered (add
a_{r+1}); the hypothesis gives a_{r+1}+M ≤ S_r−M+1, so the two intervals
overlap or touch and [M, S_{r+1}−M] is covered. S_r → ∞. ∎

**Tail beyond A₀.** If a_{r+1} ≥ A₀ := (C_k + 2M − 1)/(σ − 1), then by
Lemma 1, S_r ≥ σ·a_{r+1} − C_k ≥ a_{r+1} + 2M − 1, i.e. the Lemma 2 tail
condition holds. So the tail condition only needs exact checking for
a_{r+1} < A₀, which is a finite list.

**Computation.** `solver.c` finds the candidate g = last non-representable
integer ≤ X by an exact subset-sum bitset (X enlarged until g ≤ X/2), sets
M = g+1, computes A₀ in exact rational arithmetic, finds the last index r
where the tail condition fails (exact check below A₀), and chooses m at
least that index + 1, at least the number of powers < M (so every power
≤ g is among the first m, making the bitset test of g conclusive), and
with S_m ≥ 2M; m is then increased if needed until the coverage check
passes. Coverage of [M, S_m − M] by the first m powers is checked on
[M, ⌊S_m/2⌋] by bitset, the rest following by complement symmetry
(n is a subset sum of the first m iff S_m − n is). The bitset also confirms
g itself is not a subset sum of the first m powers, hence not representable
at all. By Lemma 2 every integer ≥ M is representable, so T_k(D) = g.

## Verification

- **Adversarial second implementation:** `verify_indep.py` (Python big-int
  bitset, powers in reverse order, exact `Fraction` arithmetic) re-checks
  each claimed (D, k, T, m) from scratch: σ > 1, powers ≤ T within the
  first m, exact tail below A₀, T non-representable, coverage of
  [T+1, ⌊S_m/2⌋]. All six new values PASS (logs in `logs/`).
- **Controls reproduced:** T₃({3,5,6,7}) = 242,741; T₂({3,4,9,16}) =
  3,948,300; T₁({3,4,9,12}) = 879; T₄({3,5,6,7}) = 10,058,142 (Martini).
- **Negative controls:** tampered claims T±1 for {3,5,6,7}, k = 3 are
  rejected by `verify_indep.py`; the σ = 1 set {3,5,7,13} is rejected by
  both programs (σ ≤ 1).
- `run_tests.sh` runs the controls and a clean-copy check; `run_tests.sh
  --full` additionally re-verifies all six new values with the independent
  Python implementation (several minutes, ~1 GB RAM).

## Files

- `solver.c` — primary exact solver (C, bitset + Graham tail).
- `verify_indep.py` — independent verifier (Python stdlib only).
- `enumerate_sets.py` — enumeration of the 91 minimal four-base sets and
  the nine with σ ≥ 1.06.
- `results.json` — values and certificates (m, S_m, A₀).
- `NOVELTY.md` — novelty search record and its gaps.
- `logs/` — run logs.
- `SHA256SUMS` — checksums.

## Disclosure and signature

David Balsa <davidbp87@gmail.com>. Consent: yes. This work was produced by
Muse (Meta) Spark 1.3, an AI agent, under David Balsa's authorisation;
David authorised the work but did not personally check the mathematics or
the code. No peer review. The claims should be treated as unrefereed until
independently checked.

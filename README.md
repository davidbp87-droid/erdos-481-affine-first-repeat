# Erdős Problem #481: first-repeat depths for affine families, a,b <= 16

## Claim (finite partial advance; not a solution of #481, no prize claim)

For maps x -> a_i x + b_i (i = 1,2,3) with sum 1/a_i > 1, let A_1 = (1),
A_{k+1} = (a_i x + b_i)_{x in A_k, i}. Exact census of the first depth
d at which a repeated element appears, over all 73,728 families with
2 <= a_1 <= a_2 <= a_3 <= 16 and 1 <= b_i <= 16 (`data.csv`):

depth:  1     2     3     4     5     6     7     8     9    10   11   12   13   14
count:  9918  9835  12725 13572 10827 9249  5018  2124  236  42   22   102  12   46

Maximum first-repeat depth in the box is 14, attained by 46 families,
all with a = (2,2,13) (b patterns listed by `target481.c`, e.g.
b = (2,15,1)). Every family in the box repeats by depth 14.

Indexing correction (2026-12-27, after review): here depth d is the
number of times the maps are applied, so with A_1 = (1) the first
repeat at depth d lies in A_{d+1}, not in A_d as an earlier sentence
said. In particular the maximum depth 14 means a first repeat in
A_15, and "repeats by depth 14" means by A_15. The tabulated depths
and counts are unchanged.

## Prior work (declared honestly)

#481 (must some A_k repeat when sum 1/a_i > 1?) is resolved: Klarner
(1982), generalised by Kolpakov–Talambutsa (2022), with an independent
thread proof by Barreto. This package is only a finite census of
first-repeat depths in a bounded box; it proves nothing in general.
Note a = (2,3,7) has sum 1/a_i < 1 and is excluded from the census.

## Novelty check (2026-12-26)

Checked before computing: OEIS searches for affine-map first repeats
(2x+1/3x+1/5x+1); Zenodo/DataCite and web searches for Erdős 481
December-2026 claims; erdosproblemaday submissions for #481. No earlier
first-repeat-depth census for this box was located in those sources.
Absence of a located source is not proof none exists; no priority claim
is made.

## Method and exactness

Complete enumeration: at each depth all 3^d word values are generated
and checked for duplicates (C: sort-based, `census481.c`; the 58
families unresolved at depth 12 are resolved to depth 13/14 by
`target481.c`). `verify_independent.py` is an independent set-based
Python implementation: full census of the smaller box a <= 8, b <= 6
(distribution 690,573,416,268,153,56,4 for depths 1..7, i.e. first
repeats in A_2..A_8, matching C),
the extremal family a = (2,2,13), b = (2,15,1) checked to depth 14
with witness words, and negative controls above.

## Reproduce

    ./run.sh
    gcc -O3 -o census481 census481.c && nice -n 10 ./census481 16 16 12
    gcc -O3 -o target481 target481.c && nice -n 10 ./target481

Not peer reviewed.

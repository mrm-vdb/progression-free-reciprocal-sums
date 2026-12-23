# Progression-free reciprocal sums

There is a set of positive integers with no ten-term arithmetic progression whose reciprocals sum to more than **14.14865618016856**. You can describe the entire set with two lists of base-49 digits.

Let f(k) be the supremum of the reciprocal sums of sets of positive integers with no nonconstant k-term arithmetic progression. The certificates here give the following bounds:

| k | Strict lower bound for f(k) |
|---|--------------------------:|
| 8 | 13.7633746045278631109028 |
| 9 | 13.9487212374658024556235 |
| 10 | 14.1486561801685605418760 |

The upper endpoints in the JSON files bound the sums of these particular sets, **not** f(k). No optimality or priority claim is needed for these bounds. For the problem and earlier constructions, see [Alexander Walker, arXiv:2203.06045](https://arxiv.org/abs/2203.06045).

## The set

For k=10 start with 0. Take every positive integer whose first base-49 digit is in T and whose remaining digits are in S. Ordinary notation is used: the first digit cannot be 0.

- T contains all digits except 9, 18, 28, 29, 35, 41 and 42.
- S excludes every multiple of 7 as well as 17, 19, 30, 39, 41 and 43; all other digits are allowed.

Add 1 to every number in this set before taking reciprocals. The files for k=8 and k=9 specify their own alphabets in the same format.

## Why there is no progression

Work before the shift; a common shift does not change arithmetic progressions. Suppose a progression exists, with positive step d. If its second term is at least 49 then all but possibly its first term end in S. The verifier checks every starting residue in S or T and every nonzero step modulo 49: none gives this pattern. Therefore 49 divides d. Drop the last digit of every term. The result is a progression in the same set, with positive step d/49. A one-digit first term becomes 0, which we included for precisely this case.

Choosing a progression with the smallest possible step rules that out. The only other case is when the first two terms are both below 49. The verifier tests each of the 1,176 possible pairs directly against the digit rule.

## Bounding the infinite sum

Write b=49 and m=|S|. For a fixed positive leading digit z, each suffix of length r contributes a reciprocal of the form b^(-r)/(z+y), where y is the suffix divided by b^r plus b^(-r) for the shift. The weights b^(-r) sum to b/(b-m) over all suffixes. Normalise these weights to define a random Y. Equivalently, stop with Y=1 with probability (b-m)/b, or take Y=(s+Y')/b with probability 1/b for each digit s in S, where Y' is an independent copy. The contribution for z is b/(b-m) times the mean of 1/(z+Y).

Set M_j equal to the mean of (1-Y)^j, with M_0=1. Expanding by the first digit gives, for n>0,

    (b^(n+1)-m) M_n = sum_{j=0}^{n-1} binom(n,j) M_j sum_{s in S} (b-1-s)^(n-j).

The verifier uses the terms M_j/(z+1)^(j+1) up to j=65. The omitted geometric tail is positive and at most 1/(z*(z+1)^66), since 0 <= 1-Y <= 1. It sums the resulting rational bounds with outward rounding, including the initial term 1 from the shifted zero.

## Reproduce

Run the following with Python 3 (standard library only), without optimisation:

    python verify.py

This checks progression-freeness and both recorded endpoints for all three constructions. It does not rerun a search for better alphabets.

## Four-term progressions (additional candidate)

The [base-55 checkpoint](k4/README.md) gives a proposed bound above 4.44174303021853597302504. Its arithmetic was checked on the supplied data; a past independent progression check used the same named checkpoint, but a full replay on the exact supplied bytes is pending. This is separate from the verified k=8, 9 and 10 constructions.

# A four-term progression-free set

**Candidate bound.** The supplied checkpoint has been checked for its reciprocal sum, and a previous independent progression check passed on the same named checkpoint. The full progression check on these exact bytes remains to be reproduced. This base-55 construction gives a proposed lower bound of **4.44174303021853597302504** for f(4), the supremum of reciprocal sums over sets of positive integers with no four-term arithmetic progression of positive step. It gives no upper bound for f(4). See [Alexander Walker](https://arxiv.org/abs/2203.06045) for the problem and earlier constructions.

## Which integers?

Before shifting by 1, start with 0 and all numbers whose base-55 digits belong to

    S = {0,1,2,4,5,9,10,11,14,16,17,18,21,24,30,37,39,41,42,45,47}.

The cone at a positive integer z consists of z itself and the numbers obtained by appending any number of digits from S to z. Remove cones rooted at the seven numbers on line 2 of the checkpoint. Add cones rooted at the 396,081 numbers on line 1. Now add 1 to each retained integer and sum the reciprocals.

## Two checks, serving different purposes

1. **Progressions.** If the last three terms of a proposed progression are not added roots, their low digits are in S. The first low digit lies in S or is an added-root residue. The finite residue test forces the step to be divisible by 55. All four low digits now agree and belong to S, so none of the terms is an added root (which ends outside S). Stripping the common digit preserves membership: it shortens an allowed suffix by one, and a member could not have had a deleted prefix. This gives a progression with smaller positive step. After descent it suffices to put each added root in positions 2, 3 or 4 and test every feasible step. The C++ program uses a low-digit trie to discard impossible steps without enumerating the entire range.
2. **Reciprocal sum.** The added cones are disjoint because each root ends with a digit outside S, and the deleted roots are prefix-incomparable. The Python script bounds the contribution of each cone by a finite geometric expansion with a rigorous tail bound. It uses exact integers and fractions, subtracting an upper bound when computing the lower endpoint.

The independent progression check originally recorded 25,352,862,862 visits, 5,948,315,028 steps, and 3,411 seconds for the named checkpoint. That record and the checkpoint were archived together, but the original run did not record an input digest. The arithmetic check has been repeated for the supplied bytes: the interval is (4.44174303021853597302504, 4.44174303021853944925329). The full progression check was not repeated for this release. SHA256SUMS identifies the checkpoint for future runs.

## Reproduce

Run from this directory. Python 3 uses the standard library only; leave assertions enabled. Use a C++20 compiler for the second check.

    python certificate.py prefix_32000000000.txt
    g++ -std=c++20 -O3 reverse_verify.cpp -o verify4
    ./verify4 prefix_32000000000.txt

The progression check can take about an hour. On Windows use verify4.exe. A successful run ends with "4-AP-free by descent." To check the file itself, run sha256sum -c SHA256SUMS, or use Get-FileHash in PowerShell.


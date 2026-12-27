# How many winning positions?

Winning positions (P-positions) that fit in an n×n box. The poisoned square alone counts as one; the empty board does not.

| Box | Winning positions |
|---|---:|
| 1×1 | 1 |
| 2×2 | 2 |
| 3×3 | 5 |
| 4×4 | 10 |
| 5×5 | 23 |
| 6×6 | 48 |
| 7×7 | 129 |
| 8×8 | 322 |
| 9×9 | 867 |
| 10×10 | 2,612 |
| 11×11 | 8,037 |
| 12×12 | 26,838 |
| 13×13 | 85,555 |
| 14×14 | 256,366 |
| 15×15 | 829,383 |
| 16×16 | 3,317,972 |
| 17×17 | 10,862,859 |
| 18×18 | 37,993,832 |
| 19×19 | 146,561,777 |
| 20×20 | 451,253,296 |
| 21×21 | 1,825,627,339 |
| 22×22 | 5,943,237,416 |
| 23×23 | 21,852,642,965 |
| 24×24 | 71,209,164,430 |

18×18 through 21×21 match earlier solvers in the chomp-fast project. 22×22, 23×23 and 24×24 come from Block Sieve alone, and we could not find a complete solve of any of them published.
All three pass the solver's [self-checks](how-it-works.md#checking-a-run-against-itself): each set equals its own mirror image, and contains exactly the set for the next smaller square.
22×22 was also run on two different kinds of computer (Intel and Apple), and 23×23 three times, with identical results. 24×24 has been run once.

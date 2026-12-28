# P-position counts

**In 2D: P-positions that fit in an n×n square**

| Square | Positions | P-positions | Without turned copies |
|---|---:|---:|---:|
| 1×1 | 1 | 1 | 1 |
| 2×2 | 5 | 2 | 2 |
| 3×3 | 19 | 5 | 4 |
| 4×4 | 69 | 10 | 7 |
| 5×5 | 251 | 23 | 14 |
| 6×6 | 923 | 48 | 27 |
| 7×7 | 3,431 | 129 | 68 |
| 8×8 | 12,869 | 322 | 165 |
| 9×9 | 48,619 | 867 | 438 |
| 10×10 | 184,755 | 2,612 | 1,311 |
| 11×11 | 705,431 | 8,037 | 4,024 |
| 12×12 | 2,704,155 | 26,838 | 13,425 |
| 13×13 | 10,400,599 | 85,555 | 42,784 |
| 14×14 | 40,116,599 | 256,366 | 128,190 |
| 15×15 | 155,117,519 | 829,383 | 414,699 |
| 16×16 | 601,080,389 | 3,317,972 | 1,658,994 |
| 17×17 | 2,333,606,219 | 10,862,859 | 5,431,438 |
| 18×18 | 9,075,135,299 | 37,993,832 | 18,996,925 |
| 19×19 | 35,345,263,799 | 146,561,777 | 73,280,898 |
| 20×20 | 137,846,528,819 | 451,253,296 | 225,626,658 |
| 21×21 | 538,257,874,439 | 1,825,627,339 | 912,813,680 |
| 22×22 | 2,104,098,963,719 | 5,943,237,416 | 2,971,618,719 |
| 23×23 | 8,233,430,727,599 | 21,852,642,965 | 10,926,321,494 |
| 24×24 | 32,247,603,683,099 | 71,209,164,430 | 35,604,582,227 |

18×18 through 21×21 match earlier solvers in the chomp-fast project. 22×22, 23×23 and 24×24 come from Block Sieve alone, and we could not find a complete solve of any of them published.
All three pass the solver's [self-checks](how-it-works.md#checking-a-run-against-itself): each set equals its own mirror image, and contains exactly the set for the next smaller square.
22×22 was also run on two different kinds of computer (Intel and Apple), 23×23 three times, and 24×24 twice, with identical results.

**In 3D: P-positions that fit in an n×n×n cube**

| Cube | Positions | P-positions | Without turned copies |
|---|---:|---:|---:|
| 1×1×1 | 1 | 1 | 1 |
| 2×2×2 | 19 | 5 | 3 |
| 3×3×3 | 979 | 150 | 39 |
| 4×4×4 | 232,847 | 19,675 | 3,477 |
| 5×5×5 | 267,227,531 | 10,946,601 | 1,829,771 |
| 6×6×6 | 1,478,619,421,135 | 34,634,920,805 | 5,772,899,931 |

It gets out of hand fast. 7×7×7 has 39,405,996,318,420,159 positions, about 27,000 times as many as 6×6×6.

# Timings

**Tested with [Trident](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v15), version 15.**<br>
Times marked \* are from version 14.

This is how long the solver takes to find every P-position, on a Mac with an M4 Pro chip, 12 cores and 24 GB of memory. Each run counts the P-positions without saving them. For more counts, see [P-position counts](counts.md).

## Squares

Solved with [Block Sieve](how-it-works.md#block-sieve).

| Board | Time | P-positions |
|---|---:|---:|
| 18×18 | 0.35 s | 37,993,832 |
| 19×19 | 1.4 s | 146,561,777 |
| 20×20 | 4.8 s | 451,253,296 |
| 21×21 | 20 s | 1,825,627,339 |
| 22×22 | 1 min 18 s | 5,943,237,416 |
| 23×23 | 5 min 12 s | 21,852,642,965 |
| 24×24 | 28 min 18 s | 71,209,164,430 |

24×24 doesn't fit in this Mac's memory. It used 14 GB, and kept the rest in a file on the drive.

## 3 to 10 rows

Solved with [Gap Sieve](how-it-works.md#gap-sieve).

| Board | Time | P-positions |
|---|---:|---:|
| 100,000×3 | 13 min 52 s | 1,715,850,495 |
| 12,400×4 | 17 min 43 s | 68,557,155,299 |
| 1,673×5 | 5 min 19 s | 44,772,487,366 |
| 523×6 | 8 min 0 s | 31,721,695,447 |
| 241×7 | 5 min 10 s | 22,187,381,649 |
| 138×8 | 7 min 56 s | 12,866,708,539 |
| 87×9 | 1 min 59 s | 5,196,565,547 |
| 63×10 | 2 min 48 s | 3,271,803,865 |

## 11 to 23 rows

Solved with [Block Sieve](how-it-works.md#block-sieve).

| Board | Time | P-positions |
|---|---:|---:|
| 48×11 | 1 min 12 s | 1,343,858,153 |
| 52×12 | 24 min 58 s | 14,447,663,107 |
| 48×13 | 21 min 34 s | 25,513,116,057 |
| 42×14 \* | 14 min 33 s | 24,153,979,416 |
| 41×15 \* | 43 min 43 s | 57,905,709,561 |
| 38×16 \* | 1 h 2 min | 82,066,357,728 |
| 35×17 \* | 57 min 19 s | 73,258,007,608 |
| 31×18 \* | 17 min 27 s | 44,277,133,503 |
| 31×19 \* | 1 h 42 min | 105,026,276,523 |
| 29×20 \* | 49 min 55 s | 96,361,765,106 |
| 28×21 \* | 1 h 46 min | 143,212,295,234 |
| 26×22 \* | 1 h 1 min | 110,186,861,265 |
| 25×23 \* | 53 min 22 s | 102,009,437,905 |

## 3D cubes

Solved with [Stack Sieve](how-it-works.md#stack-sieve).

| Block | Time | P-positions |
|---|---:|---:|
| 5×5×5 | 0.11 s | 10,946,601 |
| 6×6×6 | 6 min 56 s | 34,634,920,805 |

## Other 3D blocks

Solved with [Stack Sieve](how-it-works.md#stack-sieve).

| Block | Time | P-positions |
|---|---:|---:|
| 2×4×95 | 11 min 45 s | 10,671,769,445 |
| 2×6×33 | 10 min 7 s | 10,154,479,868 |
| 2×11×11 | 2 min 25 s | 671,980,243 |
| 3×3×46 | 55 s | 1,327,044,157 |
| 3×4×29 | 7 min 6 s | 12,934,311,654 |
| 3×8×9 | 2 min 32 s | 3,626,153,096 |
| 4×6×9 | 4 min 38 s | 12,280,721,757 |
| 4×7×7 | 36 s | 3,558,394,320 |
| 5×5×8 | 1 min 43 s | 4,911,858,158 |
| 5×6×7 | 6 min 23 s | 15,531,722,827 |

## 4D and up

Solved with [Stack Sieve](how-it-works.md#stack-sieve), in the next version.

| Block | Time | P-positions |
|---|---:|---:|
| 3×3×3×3 | 0.03 s | 842,306 |
| 8×6×2×2 | 2 min 23 s | 12,078,455,579 |
| 7×7×2×2 | 4 min 51 s | 19,272,045,322 |
| 15×4×2×2 | 6 min 37 s | 24,243,069,509 |
| 4×4×2×2×2 | 15 s | 1,447,628,739 |
| 11×2×2×2×2 | 4 min 9 s | 3,839,566,455 |
| 6×3×2×2×2 | 59 s | 5,080,739,021 |
| 2×2×2×2×2×2 | 0.24 s | 636,013 |
| 3×2×2×2×2×2 | 2.0 s | 116,103,522 |
| 4×2×2×2×2×2 | 3 min 3 s | 10,994,435,659 |

## Every version

| Version | What was new | Board | Time |
|---|---|---|---:|
| [Trident](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v15) | One solver for every shape | 20×20 | 4.8 s |
| [Version 14](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v14) | 3D | 6×6×6 | 7 min 25 s |
| [Block Sieve](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v13) | Marks hundreds of boards at once | 20×20 | 5.5 s |
| [Forward Sieve](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/forward-v1) | Starts from each P-position, not each board | 20×20 | 11 min 36 s |
| [Version 12](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v12-10x42) | Any width and height, not only squares | 42×10 | 12 min 16 s |
| [Version 11](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20) | 20×20, starting from a finished 19×19 | 20×20 | 22 min 24 s |
| Versions 7 to 10 | Faster each time | 18×18 | [1 min 52 s](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v7-18x18), [1 min 14 s](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v8-18x18), [1 min 6 s](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v9-18x18), [1 min 5 s](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v10-18x18) |
| [Version 6](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v6-19x19) | Faster | 19×19 | 14 min 43 s |
| [Version 5](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v5-19x19) | The first complete 19×19 | 19×19 | 37 min 54 s |

Forward Sieve and the versions before it saved every P-position to a drive as they went, so their times include that. In a rematch on the same Mac, with both saving every 20×20 position, Forward Sieve took 11 min 28 s and Trident took 5.3 s, about 130 times faster.

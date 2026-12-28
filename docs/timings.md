# Timings

Every time here is for **Block Sieve**, the current solver (version 14), unless it names an older one.

Apple M4 Pro, 12 cores, 24 GB of memory, 12 workers, Apple clang 17, `-O3 -march=native`. Single runs, 26 and 27 December 2026.

## 2D boards: counting only

| Board | Block size | Time | Most memory used for positions |
|---|---:|---:|---:|
| 18×18 | 24 | 0.38 s | 26 MB |
| 19×19 | 26 | 1.5 s | 92 MB |
| 20×20 | 26 | 5.5 s | 0.26 GB |
| 21×21 | 26 | 22.8 s | 0.87 GB |
| 22×22 | 26 | 85.3 s | 2.7 GB |
| 23×23 | 26 | 344.8 s | 8.7 GB |
| 24×24 | 28 | 1967.4 s | 29.1 GB, with 14 GB of memory and the rest on disk |

The 22×22 and 23×23 runs also listed the winning first bites. Total memory for 23×23 was 10.9 GB.
24×24 also listed them and ran its self-checks.

## 2D boards: with less memory than the board needs

Blocks that don't fit go to a scratch file on the internal drive.

| Board | Memory for positions | Time | Time with everything in memory |
|---|---:|---:|---:|
| 22×22 | 1.1 GB | 115.0 s | 92.6 s |
| 23×23 | 3.7 GB | 470.6 s | 344.8 s |
| 24×24 | 14 GB | 1967.4 s | not possible on this Mac |

24×24 wrote 120 GB, read back 967 GB, and never used more than 28.5 GB of disk at once.

## 2D boards: long ones

These list the winning first bites of every rectangle inside them.

| Board | Block size | Time | P-positions |
|---|---:|---:|---:|
| 45×11 | 32 | 39 s | 753,158,333 |
| 44×12 | 32 | 1 min 53 s | 2,616,376,803 |
| 43×13 | 32 | 5 min 4 s | 7,670,836,944 |
| 33×16 | 26 | 3 min 54 s | 13,605,458,036 |
| 42×14 | 32 | 14 min 33 s | 24,153,979,416 |
| 39×15 | 30 | 17 min 39 s | 34,125,683,461 |
| 27×20 | 26 | 9 min 54 s | 36,528,452,428 |
| 33×17 | 26 | 15 min 10 s | 36,714,497,498 |
| 29×19 | 26 | 11 min 8 s | 37,086,206,166 |
| 36×16 | 28 | 17 min 7 s | 40,072,563,726 |
| 31×18 | 26 | 17 min 27 s | 44,277,133,503 |
| 26×21 | 26 | 15 min 22 s | 51,610,759,424 |
| 41×15 | 32 | 43 min 43 s ᵃ | 57,905,709,561 |
| 38×16 | 30 | 1 h 2 min ᵃ | 82,066,357,728 |
| 29×20 | 26 | 1 h 7 min ᵃ | 96,361,765,106 |
| 31×19 | 26 | 2 h 24 min ᵃ | 105,026,276,523 |
| 26×22 | 26 | 1 h 32 min ᵃ | 110,186,861,265 |
| 28×21 | 26 | 1 h 48 min ᵃ | 143,212,295,234 |

ᵃ Too big for memory, so it also used disk.

Boards at the width + height limit of 56 need blocks of 32, which are slower.

## 3D blocks

| Block | Time | P-positions |
|---|---:|---:|
| 3×3×3 | under 0.001 s | 150 |
| 4×4×4 | 0.002 s | 19,675 |
| 5×5×5 | 0.1 s | 10,946,601 |
| 4×6×6 | 1.0 s | 48,808,661 |
| 5×5×6 | 1.1 s | 91,825,068 |
| 3×7×8 | 4.9 s | 124,706,397 |
| 2×9×12 | 14 s | 140,039,355 |
| 4×4×12 | 11 s | 476,401,585 |
| 5×5×7 | 14 s | 844,370,909 |
| 3×8×8 | 52 s | 781,853,687 |
| 5×6×6 | 15 s | 1,343,114,943 |
| 2×10×12 | 1 min 18 s | 562,153,793 |
| 2×11×11 | 2 min 21 s | 671,980,243 |
| 4×6×8 | 55 s | 2,275,092,142 |
| 4×5×10 | 53 s | 2,254,434,716 |
| 3×6×12 | 56 s | 1,993,571,838 |
| 4×7×7 | 1 min 42 s | 3,558,394,320 |
| 3×8×9 | 2 min 41 s | 3,626,153,096 |
| 5×5×8 | 1 min 37 s | 4,911,858,158 |
| 5×6×7 | 7 min 15 s | 15,531,722,827 |
| 6×6×6 | 7 min 25 s | 34,634,920,805 |

Everything fits in memory.

## Block Sieve against Forward Sieve

One after the other on the same Mac, both writing every P-position to an external SSD.

| Board | Forward Sieve | Block Sieve | Speedup |
|---|---:|---:|---:|
| 18×18 | 52.9 s | 0.76 s | 70× |
| 20×20 | 698.8 s | 8.6 s | 81× |

Both programs wrote the same positions. The new 20×20 file, once sorted, is byte-for-byte the [published catalog](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20)
(SHA-256 `b2d8e2bda7c158162fc61f14f294d5deeba0acbe96c1fd62ba1e765924a88ec4`).

21×21 with all 1.8 billion P-positions written (14.6 GB) took 101 s, most of it waiting for the drive. Forward Sieve's published time for that is 1 h 0 min 33 s.

## Both on a small cloud machine

Two virtual cores of a 2.3 GHz Xeon, 8 GB of memory, counting only. Block Sieve: 18×18 in 2.7 s, 20×20 in 35 s, 21×21 in 2 min 39 s, 22×22 in 16 min 11 s.
Forward Sieve took 97 s for 18×18 there.

## Every version so far

| Version | Result | Time |
|---|---|---:|
| [V14, Block Sieve for 2D and 3D](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v14) | 24×24 / 5×5×5 / 6×6×6 | 32m 47s / 0.1 s / 7m 25s ᵃ |
| [V13, Block Sieve](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v13) | 20×20 / 21×21 / 23×23 | 5.5 s / 23 s / 5m 45s ᵃ |
| [Forward Sieve](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/forward-v1) | 20×20 / 21×21 | 11m 36s / 1h 0m 33s |
| [V12](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v12-10x42) | 42×10, our first rectangle | 12m 16s |
| [V11](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20) | 20×20, continued from 19×19 | 22m 24s |
| [V10](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v10-18x18) | 18×18 | 1m 5s |
| [V9](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v9-18x18) | 18×18 | 1m 6s |
| [V8](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v8-18x18) | 18×18 | 1m 14s |
| [V7](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v7-18x18) | 18×18 | 1m 52s |
| [V6](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v6-19x19) | 19×19 | 14m 43s |
| [V5](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v5-19x19) | first complete 19×19 catalog | 37m 54s |

ᵃ Counting only; 8.6 s for 20×20 with every position written. Every other time includes writing results to disk. All times are from the same Mac (an M4 Pro from Forward Sieve on).

V5 to V12 looked up each board's bites among the known P-positions. Forward Sieve started from each P-position and marked the boards that reach it.
Block Sieve marks them hundreds at a time. V14 does the same in 3D. [Why that matters](how-it-works.md)

The source, reports and checksums for each release are kept under its tag. V4 had a bit-counting bug, fixed in V5, so its results should not be used.

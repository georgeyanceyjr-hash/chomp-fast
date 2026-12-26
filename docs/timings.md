# Timings

Apple M4 Pro, 12 cores, 24 GB of memory, 12 workers, Apple clang 17, `-O3 -march=native`. Single runs, 26 December 2026.

## Counting only

| Board | Block size | Time | Positions kept at the busiest moment |
|---|---:|---:|---:|
| 18×18 | 24 | 0.38 s | 26 MB |
| 20×20 | 26 | 5.5 s | 0.26 GB |
| 21×21 | 26 | 22.8 s | 0.87 GB |
| 22×22 | 26 | 85.3 s | 2.7 GB |
| 23×23 | 26 | 344.8 s | 8.7 GB |

The 22×22 and 23×23 runs also listed the winning first bites. Total memory for 23×23 was 10.9 GB.

## Against Forward Sieve

One after the other on the same Mac, both writing every winning position to an external SSD.

| Board | Forward Sieve | Block Sieve | Speedup |
|---|---:|---:|---:|
| 18×18 | 52.9 s | 0.76 s | 70× |
| 20×20 | 698.8 s | 8.6 s | 81× |

Both programs wrote the same positions. The new 20×20 file, once sorted, is byte-for-byte the [published catalog](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20)
(SHA-256 `b2d8e2bda7c158162fc61f14f294d5deeba0acbe96c1fd62ba1e765924a88ec4`).

21×21 with all 1.8 billion positions written (14.6 GB) took 101 s, most of it waiting for the drive. Forward Sieve's published time for that is 1 h 0 min 33 s.

## With the scratch file on an SSD

22×22 with `CHOMP_SPILL` on the external SSD took 97.9 s, against 85.3 s in memory.

## On a small cloud machine

Two virtual cores of a 2.3 GHz Xeon, 8 GB of memory, counting only: 18×18 in 2.7 s, 20×20 in 35 s, 21×21 in 2 min 39 s, 22×22 in 16 min 11 s.
Forward Sieve took 97 s for 18×18 there.

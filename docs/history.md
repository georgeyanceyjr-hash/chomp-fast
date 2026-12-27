# History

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

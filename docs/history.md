# History

| Version | Result | Time |
|---|---|---:|
| Block Sieve | 21×21 / 22×22 | 2m 39s / 16m 11s ᵃ |
| [Forward Sieve](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/forward-v1) | 20×20 / 21×21 | 11m 36s / 1h 0m 33s |
| [V12](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v12-10x42) | 42×10, first rectangles | 12m 16s |
| [V11](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20) | 20×20, continued from 19×19 | 22m 24s |
| [V10](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v10-18x18) | 18×18 | 1m 5s |
| [V9](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v9-18x18) | 18×18 | 1m 6s |
| [V8](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v8-18x18) | 18×18 | 1m 14s |
| [V7](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v7-18x18) | 18×18 | 1m 52s |
| [V6](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v6-19x19) | 19×19 | 14m 43s |
| [V5](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v5-19x19) | first complete 19×19 catalog | |

ᵃ Two cloud CPU cores, counting only. Every other time is from George's Mac (Forward Sieve: M4 Pro, 12 workers) and includes writing results to disk.

V5 to V12 looked up each board's bites among the known P-positions. Forward Sieve started from each P-position and marked the boards that reach it.
Block Sieve marks them hundreds at a time.

The source, reports and checksums for each release are kept under its tag. V4 had a bit-counting bug, fixed in V5, so its results should not be used.

# Block Sieve V1

Finds every nonempty Chomp P-position in a WIDTH x HEIGHT box. A fresh run needs no seed or earlier catalog.

```sh
clang++ -O3 -march=native -pthread -std=c++17 block_sieve_v1.cpp -o block_sieve_v1
./block_sieve_v1 21 21 12                 # count and hash only
./block_sieve_v1 20 20 12 new20.raw.bin   # also write positions (8 bytes each)
./block_sieve_v1 22 22 12 - 26            # optional block size, 12..32 (default 24)
```

## Idea

Write a board as its boundary word (0 = row, 1 = column, top to bottom). A bite picks a 1 and a later 0 and
**sorts** the stretch between them: zeros first, then ones. So a child is always numerically smaller.

Forward Sieve V1 marks each P-position's parents one at a time. Block Sieve splits the words by leading symbol:

1. Solve every word starting with 0.
2. From those P-positions, build the bitmap of words starting with 1 that can bite into them. The recurrence
   `V(a,b) = 0(V(a+1,b) | X(a,b+1)) | 1 V(a,b+1)` does this with whole-word ORs, about 4 passes over the data.
3. Solve the words starting with 1.

This recurses down to 12-symbol leaves (at most 924 boards), which use small lookup tables.
At the top, boards are grouped by prefix. Prefixes with equal bite distance cannot reach each other, so they run in
parallel with no atomics on the bitmaps. Finished blocks use 2 bytes per P-position and are freed after their last reader.

## Measured (2 virtual cores, Xeon 2.3 GHz, AVX-512, 8 GB cloud machine; single runs)

| Board | Block V1 | Forward V1, same machine | P-positions | Peak position store |
|---|---:|---:|---:|---:|
| 18x18 | 2.7 s | 97.4 s | 37,993,832 | 26 MB |
| 19x19 | 9.6 s | - | 146,561,777 | 79 MB |
| 20x20 | 34.7 s | - | 451,253,296 | 232 MB |
| 21x21 | 159.5 s | - | 1,825,627,339 | 789 MB |
| 22x22 | 971.4 s | - | 5,943,237,416 | 2.74 GB |
| 42x10 | 25.6 s (block 30) | - | 107,342,199 | 48 MB |

Times cover the whole run in count-and-hash mode, with no output file. Store excludes per-worker buffers and tables.
The 22x22 run used block 26 and also computed the cross-checks below.
Apple silicon has not been timed. The NEON path was checked for correctness under emulation only.

## Validation

- 20x20 output, sorted with `make_catalog`, is byte-identical to the published V11 catalog
  (SHA-256 `b2d8e2bda7c158162fc61f14f294d5deeba0acbe96c1fd62ba1e765924a88ec4`).
- 14x14, 16x16 and 18x18 match Forward V1's position sets by count and 64-bit set hash. 19x19, 21x21 and 10x42 match the published counts.
- 17 small shapes match the independent row model exactly: `python3 validate_block_v1.py ./block_sieve_v1`.
- 22x22 has no outside reference. Its 21x21 sub-box reproduces the 21x21 count and hash, and the full set hash
  (`e7a4a60cb69c6a59`) equals the hash of its transpose, a symmetry the solver never uses.

## Limits

No checkpoint or resume. Width + height must be at most 63; memory and time limit you first.
Raw output is unsorted: `./make_catalog raw.bin new.catalog.bin 20 20` sorts it to CHOMPP02 (needs temporary disk equal to the raw size).
For long rectangles, put the long side first; 42x10 is about twice as fast as 10x42.

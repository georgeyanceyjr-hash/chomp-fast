# How it works

## From trial division to a sieve, to a stamp

Finding winning positions is a lot like finding primes. In both, you go through everything in order and keep whatever has not been ruled out by something smaller.
The chomp-fast project has gone through the same three stages.

| | Finding primes | Finding winning positions |
|---|---|---|
| **Trial division**<br>V4 to V12 | Take each number. Try dividing it by the primes found so far. | Take each board. Try its bites, and look for one that lands on a winning position found so far. |
| **Sieve of Eratosthenes**<br>Forward Sieve | Take each prime. Cross out its multiples. | Take each winning position. Cross out every bigger board that can be bitten down to it. |
| **Stamping**<br>Block Sieve | Prepare a whole strip of crossed-out multiples, then press it onto the page in one go. | Combine a whole batch of winning positions into one pattern of crossed-out boards, then press it on, hundreds of boards at a time. |

Trial division asks a question about every board, and most of the answers are "no". The sieve turns that around: it only does work for the few
boards that are winning positions, about 1 in 300. But it still makes its marks one by one, scattered all over memory, which is slow.

The stamp fixes that. Many winning positions cross out overlapping sets of boards, and those sets have the same shape inside. So the solver builds the shared
pieces once, copies them where they are needed, and marks 128 to 512 boards with a single instruction, depending on the processor. The fastest prime sieves use the same idea:
they work in small segments that fit in the processor's cache, and mark the smallest primes with ready-made patterns.

The analogy has one limit. Multiples of a prime are evenly spaced, so a stamp for primes is easy to make. The boards that lead to a winning position are not.
Finding a stamp for Chomp took the two ideas below: a bite is a sort, and sorted words can be solved in halves.

## A bite is a sort

Trace the edge of a board from top to bottom. Write `1` for each new column and `0` for each row.
The 5-3-2 board becomes `11010110`.

A bite picks a `1` and a later `0`, then **sorts** everything between them: zeros first, then ones.

<img src="assets/bite.svg" width="620" alt="Biting the 5-3-2 board turns 11010110 into 10011110 by sorting 1010 into 0011">

Sorting always makes the word smaller, so in numerical order every board comes after all the boards it can be bitten down to.
Boards smaller than the full box are padded: leading zeros for missing rows, trailing ones for unused columns.

## Solving in halves

A board is a P-position (a winning position to leave your opponent) if no bite from it leaves another P-position. To solve all words of one length and weight:

1. Solve the words that start with `0`.
2. From those P-positions, build a bitmap of every word starting with `1` that can bite into one of them.
3. Solve the words that start with `1`, skipping everything marked in step 2.

Step 2 is the important one. Let `X(a,b)` be the P-positions that start with `a` zeros and `b` ones, with that prefix removed.
Let `V(a,b)` be the words that reach a P-position after `a` zeros and `b` ones have already been passed. Then

```
V(a,b) = 0·( V(a+1,b) ∪ X(a,b+1) )  ∪  1·V(a,b+1)
```

There are only `d+1` such sets at depth `d`, each about `1/2^d` of the total, so the whole bitmap costs a few passes of plain
64-bit ORs. That bitmap is the stamp.

The halving stops at 12-symbol leaves, at most 924 boards each, which use small lookup tables.

## Blocks and threads

Boards are grouped into blocks by their leading symbols. Give each `1` in that prefix a weight for how far left it sits.
Every bite between blocks lowers the total, so blocks with equal totals cannot affect each other and run in parallel, with no locks on the bitmaps.

A finished block is stored at 2 bytes per P-position and freed once no later block needs it.
For 21×21 that peaks at 789 MB, for 1.8 billion positions.

## Options

```
./chomp WIDTH HEIGHT WORKERS [OUTPUT.bin | openings | -] [BLOCK] [MEMORY_GB SCRATCH_FILE [FIRST_GB SECOND_FILE]]
```

- `OUTPUT.bin` writes every P-position as a little-endian 64-bit word, unsorted, with the padding ones removed. The file must not exist yet.
- `openings` lists every winning first bite for every rectangle in the box, as `(column,row)` from the poison at `(1,1)`.
- `-` prints only the summary.
- `BLOCK` (12 to 32, default 24) sets the block size. Use 26 for 22×22 and 30 for long thin boxes such as 42×10.
- `MEMORY_GB SCRATCH_FILE` is for boards too big for your memory: at most this much is used for finished blocks, and the rest waits in the file. See below.
- `FIRST_GB SECOND_FILE` splits the scratch space over two disks: this much on the first, the rest on the second.

`./catalog raw.bin sorted.bin WIDTH HEIGHT` sorts a raw file into the `CHOMPP02` format used by our
[downloads](catalogs.md), which explains the format and how to look a board up.

## When a board doesn't fit in memory

```sh
./chomp 24 24 12 - 28 14 scratch.tmp
```

This solves 24×24 with 14 GB for finished blocks and the rest in `scratch.tmp`, which grew to 28.5 GB. The file must not exist yet, and it disappears by itself when the run ends.
Allow a few GB of memory on top for the solver itself.

The order of the work is known from the start, so the solver always knows when each block will be needed next. When memory is full it moves out the block that will wait the longest.
Every block has a checksum that is tested each time it is read back, and the run stops if one has changed.

## Checking a run against itself

Build with `-DCROSSCHECK` and a square run prints two more facts. `mirror_hash` must equal `set_hash`, because flipping every position gives the same set.
`inner_count` and `inner_hash` must equal the result for the next smaller square. The solver uses neither fact, so they catch real errors.

```sh
c++ -DCROSSCHECK -O3 -march=native -std=c++17 -pthread src/chomp.cpp -o chomp
```

## Limits

- Width + height can be at most 56.
- There is no pause and resume.
- 23×23 needs about 11 GB of memory, or less with a scratch file. 24×24 keeps 29 GB of positions at its busiest moment.
- For long boxes, put the long side first. 42×10 runs about twice as fast as 10×42.

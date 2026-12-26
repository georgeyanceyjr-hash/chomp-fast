# How it works

## A bite is a sort

Trace the edge of a board from top to bottom. Write `1` for each new column and `0` for each row.
The 5-3-2 board becomes `11010110`.

A bite picks a `1` and a later `0`, then **sorts** everything between them: zeros first, then ones.

<img src="../assets/bite.svg" width="620" alt="Biting the 5-3-2 board turns 11010110 into 10011110 by sorting 1010 into 0011">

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
64-bit ORs. Each word handles up to 64 boards; the older sieve wrote one mark at a time.

The halving stops at 12-symbol leaves, at most 924 boards each, which use small lookup tables.

## Blocks and threads

Boards are grouped into blocks by their leading symbols. Give each `1` in that prefix a weight for how far left it sits.
Every bite between blocks lowers the total, so blocks with equal totals cannot affect each other and run in parallel, with no locks on the bitmaps.

A finished block is stored at 2 bytes per P-position and freed once no later block needs it.
For 21×21 that peaks at 789 MB, for 1.8 billion positions.

## Options

```
./chomp WIDTH HEIGHT WORKERS [OUTPUT.bin | openings | -] [BLOCK]
```

- `OUTPUT.bin` writes every P-position as a little-endian 64-bit word, unsorted, with the padding ones removed. The file must not exist yet.
- `openings` lists every winning first bite for every rectangle in the box, as `(column,row)` from the poison at `(1,1)`.
- `-` prints only the summary.
- `BLOCK` (12 to 32, default 24) sets the block size. Use 26 for 22×22 and 30 for long thin boxes such as 42×10.

`./catalog raw.bin sorted.bin WIDTH HEIGHT` sorts a raw file into the `CHOMPP02` format used by the
[20×20 download](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20):
8-byte magic, 64-bit count, 64-bit largest key, 32-bit width, 32-bit height, then the sorted keys.

## Boards bigger than memory

Set `CHOMP_SPILL` to a new file on a fast drive, and finished blocks go there instead of memory:

```sh
CHOMP_SPILL=/Volumes/SSD/chomp.tmp ./chomp 24 24 12 - 26
```

The file is deleted automatically, even if the run is stopped. Allow 2 bytes per winning position over the whole run:
about 12 GB for 22×22, and roughly 50 GB for 23×23 and 200 GB for 24×24 if growth continues as it has. Spilling has been tested up to 20×20.

## Limits

- Width + height can be at most 56.
- There is no pause and resume.
- For long boxes, put the long side first. 42×10 runs about twice as fast as 10×42.

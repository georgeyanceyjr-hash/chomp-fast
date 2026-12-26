# Complete catalogs: download one, or make your own

A catalog is every winning position that fits in a square board, in one sorted file.

| Board | Winning positions | Download | Unpacked |
|---|---:|---:|---:|
| [21×21](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v13) | 1,825,627,339 | 4.4 GB, in 3 parts | 14.6 GB |
| [20×20](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20) | 451,253,296 | 1.08 GB | 3.6 GB |

Every smaller board is inside the bigger one: 21×21 contains all of 20×20, 19×19 and so on, and every rectangle up to 21×21.

## Download 21×21

GitHub limits each file to 2 GB, so the catalog comes in three parts. Put them in one folder, then join and unpack them in one step:

```sh
cat chomp_21x21.bin.gz.part-* | gunzip > chomp_21x21.bin
```

That needs 14.6 GB of free disk on top of the download. For something smaller, the
[20×20 catalog](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/download/v11-20x20/chomp_ppositions_20x20_v11.bin.gz) is one 1.1 GB file:
`gunzip chomp_ppositions_20x20_v11.bin.gz`. Both have the same format, and everything below works for either.

`cat` glues the parts together in order and `gunzip` unpacks the result. One part alone is not usable.

If something goes wrong, check the three downloads with `shasum -a 256 chomp_21x21.bin.gz.part-*`:

```
cd2f5372fc11ec4c612ba039a4a921a9c04b3718fe997e044b63f112d4c2f2b2  chomp_21x21.bin.gz.part-a
dd0c6ca45b188a1032b0efb7ff547fa259f59cbe46c14685b69ccf3eddf0885f  chomp_21x21.bin.gz.part-b
68d52496c55e4fdaf1335ff31571aec3d6fbcd20b8276aa61c3c958a63c870e0  chomp_21x21.bin.gz.part-c
```

## Make it yourself

You need a C++17 compiler (`xcode-select --install` on a Mac, `apt install g++ make` on Ubuntu), about 3 GB of free memory and **45 GB of free disk**.

```sh
git clone https://github.com/georgeyanceyjr-hash/chomp-fast
cd chomp-fast
make
./chomp 21 21 12 raw.bin                     # 1. find every winning position
./catalog raw.bin chomp_21x21.bin 21 21      # 2. sort them
```

1. **Find.** `21 21` is the board and `12` is how many processor cores to use, so change it to suit your computer. The positions land in `raw.bin` in the order
   the solver happens to finish them, which can differ from run to run.
2. **Sort.** Putting them in numerical order means everybody ends up with the same file. This step also stops if it finds a duplicate or a position that doesn't fit the board.
   Afterwards you can delete `raw.bin`.

On an M4 Pro Mac writing to an external SSD, step 1 took 53 seconds and step 2 took 2 minutes 38 seconds.

## Check that yours matches

A SHA-256 is a fingerprint of a whole file. Change one position and it comes out completely different.

```sh
shasum -a 256 chomp_21x21.bin                # sha256sum on Linux
```

It should print:

```
fb438b44c271e8ddc5d820b77e9d1cd9fbdb43c71f96da0276429794024f928f
```

Then your file and ours are identical, down to the last byte. The download unpacks to this same file.

If you only want to check the answer and not keep the list, `./chomp 21 21 12` takes about 20 seconds and needs no disk space. Look for these in what it prints:

| Board | `p_positions` | `set_hash` |
|---|---:|---|
| 20×20 | 451253296 | `d509a62fad933269` |
| 21×21 | 1825627339 | `1b46c43b811b7208` |
| 22×22 | 5943237416 | `e7a4a60cb69c6a59` |
| 23×23 | 21852642965 | `6f183b0c9cd04e60` |
| 24×24 | 71209164430 | `702636b7dade8b57` |

`set_hash` is a fingerprint of the positions themselves, whatever order they were found in.

## Look something up

`lookup.py` needs Python 3 and nothing else. Give it a catalog and the row lengths, from the poisoned row up:

```sh
$ python3 lookup.py chomp_21x21.bin 5 3 2
Winning position: leave this for your opponent.

$ python3 lookup.py chomp_21x21.bin 10 10 10 10 10 10 10 10
Not a winning position. Bite (column,row) to win: (9,4) (6,5)
```

## What is in the file

The first 32 bytes are the header, all little-endian: the 8 letters `CHOMPP02`, then the number of positions (64-bit), the largest position (64-bit), the width (32-bit) and the height (32-bit).

After that, each position is one 64-bit number, in increasing order. Written in binary, the number traces the board's edge from the top row down:
**1 means one column to the right, 0 means one row down.**

The board with rows of 5, 3 and 2 is `11010110`:

| Step | Edge | Row |
|---|---|---|
| `11` `0` | right 2, down | top row has 2 squares |
| `1` `0` | right 1, down | next row has 3 |
| `11` `0` | right 2, down | bottom row has 5 |

So 5-3-2 is stored as the number 214. The poisoned square alone is `10`, or 2. The empty board is left out.

## Files for the game

[Play Chomp](https://georgeyanceyjr-hash.github.io/chomp-fast/play.html) uses a smaller format: it keeps only one of each mirror pair, and stores the gaps between positions instead of the positions.
The files for 19×19 (133 MB), 20×20 (408 MB) and 21×21 (1.7 GB) are on [the release page](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v13).
Download one, pick a big board in the game, and press **Open the file**. It is read straight from your disk and never uploaded. The full catalogs above work there too, once unpacked.

`tools/game-file.cpp` turns a sorted catalog into a game file.

## How we checked it

- Flipping every position over its diagonal gives back exactly the same set. The solver doesn't use this fact.
- Keeping only the positions that fit in 20×20 gives, byte for byte, the 20×20 catalog above, which an older and quite different solver made.
- The three parts were joined and unpacked again after compressing, and those are the bytes we tested.

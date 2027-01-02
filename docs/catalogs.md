# Download P-positions

Each file has every P-position that fits in the board, smaller boards included.

| Board | P-positions | Download | Unpacked |
|---|---:|---:|---:|
| 21×21 | 1,825,627,339 | [4.4 GB, in 3 parts](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v13) | 14.6 GB |
| 20×20 | 451,253,296 | [1.1 GB](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20) | 3.6 GB |
| 5×5×5 | 10,946,601 | [39 MB](https://georgeyanceyjr-hash.github.io/chomp-fast/play/chomp_5x5x5.bin.gz) | 274 MB |
| 3×3×3×3 | 842,306 | [3.0 MB](https://georgeyanceyjr-hash.github.io/chomp-fast/play/chomp_3x3x3x3.bin.gz) | 23 MB |
| 2×2×2×2×2×2 | 636,013 | [2.1 MB](https://georgeyanceyjr-hash.github.io/chomp-fast/play/chomp_2x2x2x2x2x2.bin.gz) | 20 MB |

## Grids and counts

| File | What's in it | Download |
|---|---|---:|
| 2D grid | Every known winning first bite on 118,292 boards | [4.4 MB](https://georgeyanceyjr-hash.github.io/chomp-fast/grid-2d.csv) |
| 3D and 4D+ grids | Every known winning first bite on 708 blocks | [38 KB](https://georgeyanceyjr-hash.github.io/chomp-fast/grid-3d-and-up.csv) |
| P-position counts | How many, for 115,310 boards and blocks | [2.0 MB](https://georgeyanceyjr-hash.github.io/chomp-fast/p-counts.csv) |

## Unpack it

```sh
# 20×20
gunzip chomp_ppositions_20x20_v11.bin.gz

# 21×21, with all three parts in one folder
cat chomp_21x21.bin.gz.part-* | gunzip > chomp_21x21.bin

# 5×5×5, and the others like it
gunzip chomp_5x5x5.bin.gz
```

## Look up a 2D board

[`lookup.py`](../lookup.py) needs only Python 3. Give it an unpacked file and the row lengths, starting with the poisoned row:

```sh
$ python3 lookup.py chomp_21x21.bin 5 3 2
P-position: leave this for your opponent.

$ python3 lookup.py chomp_21x21.bin 10 10 10 10 10 10 10 10
Not a P-position. Bite (column,row) to win: (9,4) (6,5)
```

## Make the 21×21 file yourself

For 21×21 you need a C++17 compiler, about 3 GB of free memory and 45 GB of free disk. Change `12` to the number of cores you want to use.

```sh
git clone https://github.com/georgeyanceyjr-hash/chomp-fast
cd chomp-fast
make
./chomp 21 21 12 raw.bin                     # find every P-position
./catalog raw.bin chomp_21x21.bin 21 21      # put them in order
```

On an M4 Pro Mac with an external SSD, that took 53 seconds and then 2 minutes 38 seconds. You can delete `raw.bin` afterwards.

## Check that it matches

`shasum -a 256 chomp_21x21.bin` (`sha256sum` on Linux) should give the same fingerprint as ours:

| File | SHA-256 |
|---|---|
| 21×21, unpacked | `fb438b44c271e8ddc5d820b77e9d1cd9fbdb43c71f96da0276429794024f928f` |
| 20×20, unpacked | `b2d8e2bda7c158162fc61f14f294d5deeba0acbe96c1fd62ba1e765924a88ec4` |
| 5×5×5, unpacked | `f47e8138f836adbe47310433ca82211fa371333b61d953f263c2965a6779f800` |
| 3×3×3×3, unpacked | `081bd33d100dda401e8cb98a13e379e65f1bbbd77bb91708523036199eeacdcc` |
| 2×2×2×2×2×2, unpacked | `926c90b5542e1dfff8ea9bbf724bc473a6dc449cc687bc4145a60310ad440294` |
| `chomp_21x21.bin.gz.part-a` | `cd2f5372fc11ec4c612ba039a4a921a9c04b3718fe997e044b63f112d4c2f2b2` |
| `chomp_21x21.bin.gz.part-b` | `dd0c6ca45b188a1032b0efb7ff547fa259f59cbe46c14685b69ccf3eddf0885f` |
| `chomp_21x21.bin.gz.part-c` | `68d52496c55e4fdaf1335ff31571aec3d6fbcd20b8276aa61c3c958a63c870e0` |

To check a result without saving a file, run `./chomp 21 21 12` and compare these:

| Board | `p_positions` | `set_hash` |
|---|---:|---|
| 20×20 | 451253296 | `d509a62fad933269` |
| 21×21 | 1825627339 | `1b46c43b811b7208` |
| 22×22 | 5943237416 | `e7a4a60cb69c6a59` |
| 23×23 | 21852642965 | `6f183b0c9cd04e60` |
| 24×24 | 71209164430 | `702636b7dade8b57` |

## The 2D file format

All numbers are little-endian.

- **Header, 32 bytes:** the 8 letters `CHOMPP02`, the number of positions (64-bit), the largest position (64-bit), the width (32-bit) and the height (32-bit).
- **Then one 64-bit number for each position**, from smallest to largest. In binary, it traces the edge of the board from the top row down: `1` is one column to the right, `0` is one row down.

The board with rows of 5, 3 and 2 is `11010110`, or 214. The poisoned square alone is `10`, or 2. The empty board is left out.

## The file format for 3D and up

There is no header. Each position is a list of heights, one byte each: how many cubes are in each stack.

| Board | Bytes for each position | In order |
|---|---:|---|
| 5×5×5 | 25 | 5 rows of 5 stacks |
| 3×3×3×3 | 27 | 3 blocks, each with 3 rows of 3 stacks |
| 2×2×2×2×2×2 | 32 | Every 2×2×2×2×2 corner, counting up with the last side changing fastest |

The first stack is the one with the violet cube. The turned copies are in there too.

On small blocks, the solver finds the same P-positions as a slow one that shares none of its code.

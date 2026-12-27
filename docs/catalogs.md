# Complete catalogs

A catalog is one file with every P-position that fits in a square board, in order.

| Board | P-positions | Download | Unpacked |
|---|---:|---:|---:|
| [21×21](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v13) | 1,825,627,339 | 4.4 GB, in 3 parts | 14.6 GB |
| [20×20](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20) | 451,253,296 | 1.1 GB | 3.6 GB |

A catalog also covers every smaller board and rectangle, so one is enough.

## Unpack it

```sh
# 20×20
gunzip chomp_ppositions_20x20_v11.bin.gz

# 21×21, with all three parts in one folder
cat chomp_21x21.bin.gz.part-* | gunzip > chomp_21x21.bin
```

## Look up a board

[`lookup.py`](../lookup.py) needs only Python 3. Give it a catalog and the row lengths, starting with the poisoned row:

```sh
$ python3 lookup.py chomp_21x21.bin 5 3 2
P-position: leave this for your opponent.

$ python3 lookup.py chomp_21x21.bin 10 10 10 10 10 10 10 10
Not a P-position. Bite (column,row) to win: (9,4) (6,5)
```

## Make it yourself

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

## The file format

For anyone writing their own program to read one. All numbers are little-endian.

- **Header, 32 bytes:** the 8 letters `CHOMPP02`, the number of positions (64-bit), the largest position (64-bit), the width (32-bit) and the height (32-bit).
- **Then one 64-bit number for each position**, from smallest to largest. In binary, it traces the edge of the board from the top row down: `1` is one column to the right, `0` is one row down.

The board with rows of 5, 3 and 2 is `11010110`, or 214. The poisoned square alone is `10`, or 2. The empty board is left out.

## 5×5×5 in 3D

[Every P-position of 5×5×5](https://georgeyanceyjr-hash.github.io/chomp-fast/play/chomp_5x5x5.bin.gz): 10,946,601 of them, 39 MB. Unpacked, it's 274 MB.

It has no header, just 25 bytes for each position: one for each stack of cubes, saying how many cubes tall it is. The first five are the stacks along one side, starting at the violet cube, and so on.
Every smaller block is in there too, and so are the turned copies.

We checked it three ways. Small blocks match a slow solver that shares none of its code, blocks one cube thick match the flat boards, and every P-position is still one when you turn it on its side.

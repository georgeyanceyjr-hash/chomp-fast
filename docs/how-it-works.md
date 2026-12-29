# How it works

A **P-position** is a board you want to leave your opponent: whatever they bite, you can win. The solver finds every one that fits in a rectangle.

## From trial division, to a sieve, to a stamp

Finding P-positions is a lot like finding primes. In both, you go through everything in order and keep whatever has not been ruled out by something smaller.
Our solvers have gone through the same three stages.

| | Finding primes | Finding P-positions |
|---|---|---|
| **Trial division**<br>V4 to V12 | Take each number. Try dividing it by the primes found so far. | Take each board. Try its bites, and look for one that lands on a P-position found so far. |
| **Sieve of Eratosthenes**<br>Forward Sieve | Take each prime. Cross out its multiples. | Take each P-position. Cross out every bigger board that can be bitten down to it. |
| **Stamping**<br>Block Sieve | Prepare a whole strip of crossed-out multiples, then press it onto the page in one go. | Combine a whole batch of P-positions into one pattern of crossed-out boards, then press it on, hundreds of boards at a time. |

Trial division has to test every board. The sieve only does work for the boards that turn out to be P-positions, about 1 in 300 on a 20×20 board.
But it still makes its marks one by one, scattered all over memory, which is slow.

The stamp fixes that. Many P-positions cross out overlapping sets of boards, so the solver builds the shared parts once and copies them wherever they are needed.
Each instruction then marks 128 to 512 boards, depending on the processor. The fastest prime sieves do something similar:
they work in small segments that fit in the processor's cache, and mark the multiples of the smallest primes with ready-made patterns.

A stamp for primes is easy to make, because the multiples of a prime are evenly spaced. The boards that lead to a P-position are not.
Making a stamp for Chomp took two ideas: a bite is a sort, and boards can be solved in halves.

## A bite is a sort

Trace the edge of a board from the top row down. Write `1` for each column you cross and `0` for each row you go down.
The board with rows of 5, 3 and 2 becomes the word `11010110`.

A bite picks a `1` and a later `0`, then **sorts** everything from one to the other: zeros first, then ones.

<img src="assets/bite.svg" width="620" alt="Biting the 5-3-2 board turns 11010110 into 10011110 by sorting 1010 into 0011">

To give every board in the rectangle a word of the same length, smaller boards are padded with zeros at the front for missing rows and ones at the end for unused columns.

Sorting always makes the word a smaller number. So in numerical order, every board comes after all the boards it can be bitten down to.

## Solving in halves

A board is a P-position if none of its bites leaves a P-position. A bite never changes how many ones a word has, so take all the words with the same length and the same number of ones:

1. Solve the words that start with `0`.
2. Using the P-positions from step 1, mark every word starting with `1` that can be bitten down to one of them.
3. Solve the words that start with `1`, skipping everything marked in step 2.

Steps 1 and 3 are smaller versions of the same problem, so each is split in half again. The splitting stops at 12 symbols. At that size there are at most 924 words, and small lookup tables finish the job.

Step 2 is where the stamp is made. All its marks go into one bitmap, with one bit for each word, and they can be built together instead of one at a time.
Every bite in step 2 starts at the leading `1`. Follow it along the word:

- `X(a,b)`: take the P-positions from step 1 and drop their first `0`. Keep those that go on with `a` zeros and then `b` ones, and drop those too.
- `V(a,b)`: the bite has passed `a` zeros and `b` ones so far. These are the endings that let it stop somewhere further on and land on a P-position.

If the next symbol is `0`, the bite can stop there or carry on. If it is `1`, it has to carry on:

```
V(a,b) = 0·( X(a,b+1) ∪ V(a+1,b) )  ∪  1·V(a,b+1)
```

`V(0,0)` is the finished bitmap: the stamp. After `d` symbols there are only `d+1` of these sets, each about `1/2^d` the size of the whole.
So the entire stamp costs about as much as a few passes over the bitmap, using only copies and ORs.

## Blocks and threads

Boards are grouped into blocks by the first symbols of their words. Give each `1` among those symbols a score: the further left it is, the higher the score.
A bite that leads to another block always lowers the total. So blocks with the same total cannot affect each other, and the solver runs them in parallel, from the lowest total to the highest.

A finished block takes 2 bytes per P-position, and is thrown away once no later block needs it.
That is why 21×21, with 1.8 billion P-positions, never holds more than 0.87 GB of them.

## Options

```
./chomp WIDTH HEIGHT WORKERS [OUTPUT.bin | openings | -] [BLOCK] [MEMORY_GB SCRATCH_FILE [FIRST_GB SECOND_FILE]]
```

- `OUTPUT.bin` writes every P-position as a little-endian 64-bit number, unsorted, with the padding removed. The file must not exist yet.
- `openings` lists every winning first bite for every rectangle that fits in the board, as `(column,row)` from the poison at `(1,1)`.
- `-` prints only the summary.
- `BLOCK` (12 to 32, default 24) is the number of symbols solved inside each block. We used 26 for 19×19 to 23×23, 28 for 24×24, and 26 to 32 for long boards.
- `MEMORY_GB SCRATCH_FILE` is for boards too big for your memory. Finished blocks use at most this much memory, and the rest wait in the file. See below.
- `FIRST_GB SECOND_FILE` splits the scratch file over two disks: this much on the first, the rest on the second.

`./catalog raw.bin sorted.bin WIDTH HEIGHT` sorts a raw file into the same format as our downloads. [The catalog page](catalogs.md) explains that format and how to look a board up.

## When a board doesn't fit in memory

```sh
./chomp 24 24 12 - 28 14 scratch.tmp
```

This solves 24×24 with 14 GB for finished blocks and the rest in `scratch.tmp`, which grew to 28.5 GB. The file must not exist yet. It won't show up in the folder, and its space is freed when the run ends.
Allow a few GB of memory on top for the solver itself.

The order of the work is known from the start, so the solver knows when each block will be needed next. When memory is full, it moves out the blocks that will wait the longest.
Every block has a checksum that is tested when it is read back, and the run stops if anything has changed.

## In 3D

`chomp3d` works the same way, one dimension up. A 2D board is a stack of rows, and a 3D position is a stack of flat boards. The bottom layers name a block, and the top layers are solved inside it, many positions at a time.
A 3D bite can cut several layers at once, so the solver keeps a separate set of marks for each square you can bite.

```
./chomp3d LAYERS ROWS COLUMNS WORKERS [OUTPUT.bin | openings | -] [DEPTH]
```

- `openings` lists every winning first bite for every block that fits inside, as `(layer,row,column)` from the poison at `(1,1,1)`.
- `DEPTH` (2 to 4) is how many layers are solved inside each block. Leave it out and the solver picks it, and turns the block the fastest way.

Everything has to fit in memory. A layer can be long: `2 4 100` works.

## Checking a run against itself

Build with `-DCROSSCHECK` and a square run prints two more facts. `mirror_hash` must equal `set_hash`, because flipping every P-position over its diagonal gives the same set.
`inner_count` and `inner_hash` must equal the `p_positions` and `set_hash` of the next smaller square. The solver uses neither fact, so they catch real errors.

```sh
c++ -DCROSSCHECK -O3 -march=native -std=c++17 -pthread src/chomp.cpp -o chomp
```

## Limits

- Width + height can be at most 56.
- There is no pause and resume.
- 23×23 needs about 11 GB of memory, or less with a scratch file. 24×24 holds 29 GB of P-positions at its busiest moment.
- For long boards, put the long side first. 42×10 runs about twice as fast as 10×42.

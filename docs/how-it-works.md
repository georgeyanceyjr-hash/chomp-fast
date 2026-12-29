# How it works

A **P-position** is a board you want to leave for your opponent. Whatever they bite, you can still win. The solver finds every P-position that fits inside a rectangle or a 3D block.

## Three methods

No single method is fastest for every shape, so the solver has three. It picks the best one for the size you ask for.

| Method | Used for |
|---|---|
| **Block Sieve** | Squares, and most other 2D boards |
| **Rows** | Long 2D boards with up to 10 rows |
| **Layers** | 3D blocks, and long 2D boards the other two can't handle |

When two methods can solve the same board, they find exactly the same P-positions. We use that to test them.

Most of this page is about Block Sieve. [Rows](#long-boards) and [layers](#in-3d) come after it.

## Finding P-positions is like finding primes

A number is prime if no smaller prime divides it. A board is a P-position if no bite turns it into a smaller P-position.
In both cases, you go from small to large and keep whatever the earlier finds don't rule out.

People have found faster and faster ways to list primes. Our solvers went through the same three stages.

| | Finding primes | Finding P-positions |
|---|---|---|
| **Trial division**<br>our versions 4 to 12 | Take each number. Try dividing it by the primes found so far. | Take each board. Try its bites, and see if one leaves a P-position found so far. |
| **Sieve of Eratosthenes**<br>Forward Sieve | Take each prime. Cross out its multiples. | Take each P-position. Cross out every larger board that one bite can turn into it. |
| **Stamping**<br>Block Sieve | Prepare a pattern of crossed-out multiples, then copy it onto a whole stretch of numbers at once. | Prepare a pattern of crossed-out boards from many P-positions, then copy it onto hundreds of boards at once. |

Trial division has to test every board. The sieve does its work only when it finds a P-position, and those are rare: about 1 board in 300 on a 20×20.
But the sieve makes its marks one at a time, in places scattered all over memory, and that is slow.

A stamp makes many marks at once. Different P-positions often cross out some of the same boards, so the solver works out the shared parts once and copies them.
Each instruction then marks 128 to 512 boards, depending on the processor.

Stamps are easy to make for primes, because the multiples of a prime are evenly spaced. The boards crossed out by a P-position are not.
Making a stamp for Chomp took two ideas. A bite can be written as a sort, and a set of boards can be solved one half at a time.

## A bite is a sort

First, turn each board into a word made of `0` and `1`. Follow the staircase edge of the board from the top row down. Write `1` for each column you cross and `0` for each row you go down.
A board with rows of 5, 3 and 2 squares becomes `11010110`.

To bite, pick a `1` and any `0` after it. Then **sort** the part of the word from that `1` to that `0`, so its zeros come first and its ones come last.

<img src="assets/bite.svg" width="620" alt="Biting the 5-3-2 board turns 11010110 into 10011110 by sorting 1010 into 0011">

Boards inside the same rectangle all get words of the same length. Smaller boards get extra zeros at the front, for the rows they don't have, and extra ones at the end, for the columns they don't have.

Read as a binary number, a word always gets smaller when you bite. So if you go through the words in numerical order, you reach every board after all the boards its bites can leave.

## Solving one half at a time

Sorting never changes how many ones a word has. So take all the words with a certain length and a certain number of ones, and solve them in three steps:

1. Solve the words that start with `0`.
2. Look at the words that start with `1`. Mark each one that has a bite leaving a P-position from step 1.
3. Solve the words that start with `1`, skipping the marked ones.

Steps 1 and 3 are smaller versions of the same problem, so they are split in half too, and so on. The splitting stops at words of 12 symbols. There are at most 924 of those with the same number of ones, and small lookup tables finish the job.

Step 2 makes the stamp. The marks are stored as single bits, one for each word, so the computer can handle hundreds of them together.

### How the stamp is made

This part has the most detail. You can skip it and still follow the rest.

Every bite in step 2 starts at the first `1` of the word and stops at some later `0`. Read the word one symbol at a time from there, and count how many zeros and ones the bite has covered since that first `1`. Call them `a` and `b`.

Now the question is how the word can end. The solver uses two kinds of sets of endings:

- `X(a,b)` comes from the P-positions of step 1. Take the ones whose words begin with `0`, then `a` zeros, then `b` ones, and keep only what comes after that.
- `V(a,b)` is what we want: the endings that let the bite stop somewhere later and leave a P-position.

If the next symbol is `0`, the bite can stop there. Sorting then gives `0`, then `a` zeros, then `b+1` ones, so the ending must be in `X(a,b+1)`. Or the bite can keep going, with one more zero covered.
If the next symbol is `1`, the bite has to keep going. Together, that gives a rule, where `∪` means "in either set":

```
V(a,b) = 0·( X(a,b+1) ∪ V(a+1,b) )  ∪  1·V(a,b+1)
```

`V(0,0)` is the finished stamp. To get it, the solver starts from the smallest sets and works back.
After `d` symbols there are only `d+1` different sets, and each has about `1/2^d` as many bits as the whole stamp. Added together, they are only a few times the size of the stamp, so making it is cheap.

## Blocks and threads

The solver groups boards into blocks. All the boards in a block have words that begin with the same symbols.

Some blocks can be solved at the same time, on different processor cores. To find out which, each block gets a score. Every `1` at the start of its words adds points, and more points the further left it is.
A bite that leads to another block always leads to one with a lower score. So blocks with the same score never depend on each other. The solver starts with the lowest score and does all the blocks with the same score together.

A finished block takes 2 bytes for each P-position. The solver deletes it as soon as no later block needs it.
That is why 21×21, with 1.8 billion P-positions, never has more than 0.87 GB of them in memory.

## Long boards

Take a board with 5 rows, with row 1 the longest. If you know the lengths of rows 2 to 5, **at most one length for row 1 gives a P-position**. If there were two, you could bite the longer one down to the shorter one, and a bite never leads from one P-position to another.

So the rows method doesn't test every board. For each choice of rows 2 to 5, it finds that one length for row 1. It is the shortest length that no bite in the other rows rules out.

To find it quickly, the solver keeps lists of the lengths that are ruled out. When a row gets one square longer, its list gains at most one new length, so the solver never has to make a list again from the beginning.

This is fast. Every board with 5 rows and up to 256 columns takes 2 seconds on two cores.

The limit is memory, because each extra row means many more lists. To save space, the solver throws away what it can't need again.
Row 1 is never shorter than row 2, and row 2 only gets longer during a run. So any length shorter than row 2 can be dropped from every list. That is how 109×8 fits in 5 GB.

## Options

```
./chomp SIZE [options]
```

- `SIZE` is like `24x24`, `400x5` or `5x5x5`.
- `--openings` lists the winning first bites of every board that fits inside that size. A bite is written `(column,row)`, and the poison is at `(1,1)`. In 3D, the three numbers are in the same order as the size you typed.
- `--out FILE` saves every P-position to a new file. In 2D, each one is a 64-bit number (little-endian): the board's word, without the extra zeros and ones that made it longer. They are not in order.
- `--scratch FILE` is for boards that don't fit in memory. Finished blocks use up to `--memory` GB, and the rest wait in this file. [More below](#when-a-board-doesnt-fit-in-memory).
- `--scratch2 GB FILE` adds a second scratch file on another disk. The first file holds up to this many GB, and the second holds the rest.
- `--block N` (12 to 40) sets the size of the blocks in Block Sieve: how many symbols of the word are solved inside each one. You don't need it, because the solver picks a good size.
- `--depth N` (2 to 4) sets how many layers are solved together in 3D. It also keeps the block the way you typed it. Without it, the solver turns the block the way it expects to be fastest.

The older way of typing it, `./chomp 20 20 12 openings`, still works. The 12 is the number of threads.

`./catalog raw.bin sorted.bin WIDTH HEIGHT` sorts a file made with `--out` into the same format as our downloads. [The catalog page](catalogs.md) explains that format and how to look a board up.

## When a board doesn't fit in memory

```sh
./chomp 24x24 --block 28 --memory 14 --scratch scratch.tmp
```

This solves 24×24 with 14 GB of memory for finished blocks. The rest wait in `scratch.tmp`, which grew to 28.5 GB. The solver itself needs a few GB of memory more.
The name must not be in use already. You won't see the file in the folder during the run, and its space is freed when the run ends.

The solver knows the order of its work from the start, so it knows when it will need each block again. When memory is full, it moves out the blocks it won't need for the longest time.
It also checks that every block comes back from the disk unchanged. If one doesn't, the run stops.

## In 3D

The layers method uses the same ideas as Block Sieve. A 2D board is a stack of rows, and a 3D position is a stack of flat boards, called layers.
Positions with the same bottom layers go in the same block. Inside a block, the solver works out the top layers for many positions at a time.

A 3D bite can cut through several layers at once. To keep track, the solver has a separate set of marks for each square where a bite can start.

This method has no scratch file, so everything has to fit in memory.

## How we check the results

A mistake in the solver could give a wrong answer that looks right. So we check the results in several different ways.

### What a correct answer looks like

A correct list of P-positions follows two rules:

1. If a board is on the list, none of its bites leaves a board on the list.
2. If a board is not on the list, at least one of its bites does.

<img src="assets/check-rules.svg" width="620" alt="The corner with three squares is a P-position, because neither of its bites leaves a P-position. The 2×2 board is not one, because biting (2,2) leaves that corner.">

Only one list can follow both rules. We can show that by building it, from the smallest board up:

- The poison on its own is on the list, because there are no bites left that could break rule 1.
- For any other board, look at what its bites leave. Those boards are all smaller, so we already know which of them are on the list.
- If at least one is on the list, this board can't be. If none are, this board must be.

There is never a choice to make, so there is only one possible list. Mathematicians call this kind of argument *induction*.

This is what makes checking possible. Two correct solvers must give the same list, however differently they work. If their lists differ, at least one solver is wrong.

### Comparing with a slow solver

We also wrote a very simple solver. It goes through the boards from small to large and applies the two rules directly.
It's much too slow for big boards. But it's short enough to check by reading it, and it shares no code with the fast one.

The two solvers must find exactly the same P-positions on 17 rectangles, such as 9×9 and 25×3, and on 8 small 3D blocks. You can run these tests yourself with `make check`. GitHub also runs them every time we change the code.

### Solving the same board in different ways

The slow solver can't handle big boards, so for those we compare the fast methods with each other. Block Sieve, rows and layers work in very different ways, so they are unlikely to make the same mistake.

When only one method can handle a board, we run it twice. If we can, we change something the second time, such as turning the board on its side or using a different number of processor cores.

### The mirror test

Flip a board over its diagonal, so that its rows become columns. It's still the same game, because every bite has a mirror image too. So the mirror image of a P-position must also be a P-position.

Here are all five P-positions that fit in a 3×3 square:

<img src="assets/check-flip.svg" width="620" alt="The five P-positions that fit in a 3×3 square. Three are their own mirror images, and the other two are mirror images of each other.">

If the solver missed one of the bottom two, this test would catch it.

### The smaller square test

Whether a board is a P-position depends only on its own shape, not on the size of the square you started from. So if you solve 3×3 and keep only the P-positions that fit in 2×2, you must get exactly the same list as solving 2×2.

<img src="assets/check-inside.svg" width="620" alt="Two of the five P-positions fit in a 2×2 square. The other three stick out.">

Block Sieve doesn't use either fact to find its answers, so both are real tests. Our results for 22×22, 23×23 and 24×24 pass both.

To run both tests yourself, build the solver this way and solve a square:

```sh
c++ -DCROSSCHECK -O3 -march=native -std=c++17 -pthread src/chomp.cpp -o chomp
./chomp 14x14 --method sieve
```

It prints a few extra numbers. For the mirror test, `mirror_hash` must equal `set_hash`. For the smaller square test, `inner_count` and `inner_hash` must equal the `p_positions` and `set_hash` you get from 13×13.

### Comparing billions of positions

24×24 has 71 billion P-positions, far too many to compare one by one. Instead, the solver turns the whole list into one short code, called a *hash*.

It scrambles each P-position into a 64-bit number, then adds up all of those numbers and keeps the last 64 bits. The order doesn't change the total, so it doesn't matter which P-positions were found first.
If even one is missing, the code changes completely:

| P-positions that fit in 3×3 | Code |
|---|---|
| All five | `35ef864495e0bf3e` |
| One missing | `4d4c4f419bd6b863` |

If two runs give the same code and the same count, their lists are almost certainly the same. The chance of two different lists having the same code is about 1 in 18 billion billion.

### What "Verified by us" means

On [the grid](grid.html), a board says **Verified by us** in two cases:

- **Someone else published it first.** We solved it too, and our winning bites match theirs.
- **We published it first.** We solved it at least twice, and the results match.

Boards that say **Proved for every size** don't need a computer. There is a proof that covers every board of that kind, however big it is.

These checks are strong evidence, but they are not a mathematical proof. The best check of all is someone else solving the same boards with their own solver. If you do, [tell us what you find](https://github.com/georgeyanceyjr-hash/chomp-fast/issues/new).

## Limits

- Block Sieve stops at width + height = 71, or 63 when it saves the P-positions to a file. Wide boards near that limit need a lot of memory.
- You can't pause a run and continue it later.
- 23×23 needs about 11 GB of memory, or less with a scratch file. 24×24 has up to 29 GB of P-positions waiting at once.

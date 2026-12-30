# How it works

A **P-position** is a board you want to leave for your opponent. Whatever they bite, you can still win. The solver finds every P-position that fits inside a rectangle or a 3D block.

## Three methods

No single method is fastest for every shape, so the solver has three. It picks the best one for the size you ask for.

| Method | Used for |
|---|---|
| **[Block Sieve](#block-sieve)** | Squares, and most other 2D boards |
| **[Gap Sieve](#gap-sieve)** | Long 2D boards with up to 10 rows |
| **[Stack Sieve](#stack-sieve)** | 3D blocks, and long 2D boards the other two can't handle |

When two methods can solve the same board, they find exactly the same P-positions. We use that to test them.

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

## Block Sieve

This is the one for squares and most other 2D boards.

### A bite is a sort

First, turn each board into a word made of `0` and `1`. Follow the staircase edge of the board from the top row down. Write `1` for each column you cross and `0` for each row you go down.
A board with rows of 5, 3 and 2 squares becomes `11010110`.

To bite, pick a `1` and any `0` after it. Then **sort** the part of the word from that `1` to that `0`, so its zeros come first and its ones come last.

<img src="assets/bite.svg" width="620" alt="Biting the 5-3-2 board turns 11010110 into 10011110 by sorting 1010 into 0011">

Boards inside the same rectangle all get words of the same length. Smaller boards get extra zeros at the front, for the rows they don't have, and extra ones at the end, for the columns they don't have.

Read as a binary number, a word always gets smaller when you bite. So if you go through the words in numerical order, you reach every board after all the boards its bites can leave.

### Solving one half at a time

Split the boards into two halves:

- **First half:** boards with an empty top row. Their words start with `0`.
- **Second half:** boards with something in the top row. Their words start with `1`.

Here are all the boards in 2×2:

<img src="assets/half-split.svg" width="620" alt="The five boards in a 2×2 square. Two have an empty top row: the poison alone, and two squares side by side. Three have something in the top row: the column of two, the corner of three, and the full square.">

A bite can empty the top row, but it can never fill it. So the first half never needs to know about the second. That lets the solver work in three steps:

1. **Solve the first half.** The poison alone is a P-position. Two squares side by side isn't, because you can bite it down to the poison.
2. **Stamp the second half.** Cross out every board that has a bite leaving a P-position from step 1. Here, that's the column of two.
3. **Solve what's left of the second half.** The corner of three has no bite that leaves a P-position, so it is one. The full square isn't, because you can bite it down to that corner.

<img src="assets/half-steps.svg" width="620" alt="Step 1: the poison alone is a P-position. Two squares side by side is not, because you can bite it down to the poison. Step 2: the column of two is crossed out, because you can bite it down to the poison. Step 3: the corner of three is a P-position. The full square is not, because you can bite it down to the corner.">

On bigger boards, each half is split in half again by the next symbol of the word, and so on until the pieces are small. The smallest have at most 924 boards, and lookup tables finish the job.

Step 2 is what makes it fast. The crossings-out are stored as single bits, one for each board, so the computer can stamp hundreds of them at once.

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

### Blocks and threads

The solver groups boards into blocks. All the boards in a block have words that begin with the same symbols.

Some blocks can be solved at the same time, on different processor cores. To find out which, each block gets a score. Every `1` at the start of its words adds points, and more points the further left it is.
A bite that leads to another block always leads to one with a lower score. So blocks with the same score never depend on each other. The solver starts with the lowest score and does all the blocks with the same score together.

A finished block takes 2 bytes for each P-position. The solver deletes it as soon as no later block needs it.
That is why 21×21, with 1.8 billion P-positions, never has more than 0.87 GB of them in memory.

## Gap Sieve

This is the one for long 2D boards with up to 10 rows.

Take a board with 5 rows, with row 1 the longest. If you know the lengths of rows 2 to 5, **at most one length for row 1 gives a P-position**. If there were two, you could bite the longer one down to the shorter one, and a bite never leads from one P-position to another.

So Gap Sieve doesn't test every board. For each choice of rows 2 to 5, it finds that one length for row 1. It is the shortest length that no bite in the other rows rules out: the first gap in the list.

To find it quickly, the solver keeps lists of the lengths that are ruled out. When a row gets one square longer, its list gains at most one new length, so the solver never has to make a list again from the beginning.

This is fast. Every board with 5 rows and up to 256 columns takes 2 seconds on two cores.

The limit is memory, because each extra row means many more lists. To save space, the solver throws away what it can't need again.
Row 1 is never shorter than row 2, and row 2 only gets longer during a run. So any length shorter than row 2 can be dropped from every list. That is how 109×8 fits in 5 GB.

## Stack Sieve

This is the one for 3D. It uses the same ideas as Block Sieve. A 2D board is a stack of rows, and a 3D position is a stack of flat boards, called layers.
Positions with the same bottom layers go in the same block. Inside a block, the solver works out the top layers for many positions at a time.

A 3D bite can cut through several layers at once. To keep track, the solver has a separate set of marks for each square where a bite can start.

## How we check the results

**Verified by us** on [the grid](grid.html) means we solved the board ourselves and the winning bites matched, either with whoever published them first or with a second run of our own.

We also test the solver in four ways:

- **Against a slow, simple solver.** It shares no code with the fast one, and both must find exactly the same P-positions on small boards.
- **Against itself.** Block Sieve, Gap Sieve and Stack Sieve must agree on boards that all three can solve.
- **The mirror test.** Flip a P-position over its diagonal, and you must get another P-position.
- **The smaller square test.** The P-positions of 3×3 that fit in 2×2 must be exactly the P-positions of 2×2.

## When a board doesn't fit in memory

Block Sieve can keep part of its work on a drive. This is how we solve 24×24:

```sh
./chomp 24x24 --block 28 --memory 14 --scratch scratch.tmp
```

It keeps up to 14 GB of finished blocks in memory, and the rest wait in `scratch.tmp`. The whole run took 28 min 18 s, 17 GB of memory and about 28 GB on the drive.
The file is deleted when the run ends.

Trident knows the order of its work from the start, so it knows when it will need each block again. When memory is full, it moves out the blocks it won't need for the longest time.
It also checks that every block comes back from the drive unchanged. If one doesn't, the run stops.

Gap Sieve and Stack Sieve can't do this. With them, everything has to fit in memory.

## Limits

- **Block Sieve** stops at width + height = 71, or 63 when it saves the P-positions to a file.
- **Gap Sieve** stops at 10 rows, and can't save the P-positions to a file.
- **Stack Sieve** runs out of memory before it reaches a limit on size.
- You can't pause a run and continue it later.

Memory is usually what stops you. These are about as big as our 24 GB Mac can do:

| Board | Method | Memory |
|---|---|---:|
| 23×23 | Block Sieve | 11 GB |
| 60×11 | Block Sieve | 14 GB |
| 12,000×4 | Gap Sieve | 16 GB |
| 6×6×6 | Stack Sieve | 14 GB |

24×24 needs more than that, so it [keeps part of its work on a drive](#when-a-board-doesnt-fit-in-memory).

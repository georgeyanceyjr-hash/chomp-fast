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

Stamps are easy to make for primes, because the multiples of a prime are evenly spaced. The boards crossed out by a P-position are not, and that's the hard part.

## Block Sieve

This is the one for squares and most other 2D boards.

It goes from small boards to large ones. Every time it finds some P-positions, it crosses out all the larger boards that one bite can turn into them. Those can't be P-positions. Whatever is never crossed out is a P-position.

It's fast because it doesn't cross boards out one at a time. It crosses out hundreds at once.

*A full explanation is coming soon.*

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
The solver takes all the positions with the same bottom layers, and works out their top layers many at a time.

A 3D bite can cut through several layers at once. To keep track, the solver has a separate set of marks for each square where a bite can start.

## How we check the results

**Verified by us** on [the grid](grid.html) means we solved the board ourselves and the winning bites matched, either with whoever published them first or with a second run of our own.

We also test the solver in four ways:

- **Against a slow, simple solver.** It shares no code with the fast one, and both must find exactly the same P-positions on small boards.
- **Against itself.** Block Sieve, Gap Sieve and Stack Sieve must agree on boards that all three can solve.
- **The mirror test.** Flip a P-position over its diagonal, and you must get another P-position.
- **The smaller square test.** The P-positions of 3×3 that fit in 2×2 must be exactly the P-positions of 2×2.

## When a board doesn't fit in memory

Block Sieve can keep part of its work on a drive. For 24×24, it kept up to 14 GB of finished work in memory, and the rest waited in a file on the drive.
The whole run took 28 min 18 s, 17 GB of memory and about 28 GB on the drive.

Trident knows the order of its work from the start, so it knows when it will need each piece again. When memory is full, it moves out the pieces it won't need for the longest time.
It also checks that every piece comes back from the drive unchanged. If one doesn't, the run stops.

Gap Sieve and Stack Sieve can't do this. With them, everything has to fit in memory.

## Limits

- **Block Sieve** stops at width + height = 71, or 63 when it saves the P-positions to a file.
- **Gap Sieve** stops at 10 rows, and can't save the P-positions to a file.
- **Stack Sieve** stops when one layer has more than 65,535 positions (18,500 in the version 15 download). A layer is usually the shortest side by the longest, so it can be up to 3×71, 4×32, 5×20 or 6×15. Most blocks run out of memory first.
- You can't pause a run and continue it later.

Memory is usually what stops you. These are about as big as our 24 GB Mac can do:

| Board | Method | Memory |
|---|---|---:|
| 23×23 | Block Sieve | 11 GB |
| 60×11 | Block Sieve | 14 GB |
| 12,000×4 | Gap Sieve | 16 GB |
| 6×6×6 | Stack Sieve | 14 GB |
| 3×3×50 | Stack Sieve | 12 GB |

24×24 needs more than that, so it [keeps part of its work on a drive](#when-a-board-doesnt-fit-in-memory).

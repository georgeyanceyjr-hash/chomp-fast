<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/logo-dark.svg">
    <img src="docs/assets/logo-light.svg" width="560" alt="chomp-fast">
  </picture>
</p>

<p align="center"><b>The P-position finder.</b><br>
Every P-position in <a href="https://en.wikipedia.org/wiki/Chomp">2D Chomp</a>, on every board up to 24×24.<br>
Every P-position in <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/3d.html">3D Chomp</a>, on every block up to 6×6×6.</p>

<p align="center">
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-grid-dark.svg"><img src="docs/assets/card-grid-light.svg" width="49%" alt="Open the grid: every known winning first bite"></picture></a>
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/grid-3d.html"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-grid3-dark.svg"><img src="docs/assets/card-grid3-light.svg" width="49%" alt="Open the 3D grid: every known winning first bite for blocks of cubes"></picture></a>
  <br>
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-doubles-dark.svg"><img src="docs/assets/card-doubles-light.svg" width="49%" alt="Open the doubles: every rectangle with more than one winning first bite"></picture></a>
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/play.html"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-play-dark.svg"><img src="docs/assets/card-play-light.svg" width="49%" alt="Play Chomp in 2D or 3D, against the bot or a friend"></picture></a>
</p>

<p align="center">
  <a href="https://github.com/georgeyanceyjr-hash/chomp-fast/actions/workflows/check.yml"><img src="https://github.com/georgeyanceyjr-hash/chomp-fast/actions/workflows/check.yml/badge.svg" alt="check"></a>
</p>

Take turns biting a chocolate bar. Each bite takes a square and everything above it and to its right. Eat the poisoned corner and you lose. Leave your opponent a **P-position** and you can always win, whatever they bite.

## How fast?

| Board | Time | P-positions |
|---|---:|---:|
| 18×18 | 0.38 s | 37,993,832 |
| 19×19 | 1.5 s | 146,561,777 |
| 20×20 | 5.5 s | 451,253,296 |
| 21×21 | 23 s | 1,825,627,339 |
| 22×22 | 1 min 25 s | 5,943,237,416 |
| 23×23 | 5 min 45 s | 21,852,642,965 |
| 24×24 | 32 min 47 s | 71,209,164,430 |

Counting only, on an Apple M4 Pro with 12 workers and 24 GB of memory. 24×24 is too big for that much memory, so it also used 28 GB of disk. [All the timings](https://georgeyanceyjr-hash.github.io/chomp-fast/timings.html).

**About 80 times faster than our last version.** With both writing every 20×20 position to disk on the same Mac, Forward Sieve took 11 min 39 s and this took 8.6 s.

**From trial division, to the sieve of Eratosthenes, to a stamp.** Our first solvers worked like trial division: take each board and test it against
the P-positions found so far. Forward Sieve worked like Eratosthenes: take each P-position and cross out every board that leads to it.
This one builds a whole pattern of crossings-out at once and stamps it onto hundreds of boards at a time. [How it works →](https://georgeyanceyjr-hash.github.io/chomp-fast/how-it-works.html)

**The code is free to use**, under the [MIT license](LICENSE). [See the code on GitHub →](src/chomp.cpp)

## More results

- [The best of Chomp](https://georgeyanceyjr-hash.github.io/chomp-fast/best-of-chomp.html): the best pages, data and papers
- [Patterns in the winning bites](https://georgeyanceyjr-hash.github.io/chomp-fast/patterns.html): what's proven, and what we've only seen
- [3D Chomp](https://georgeyanceyjr-hash.github.io/chomp-fast/3d.html): every block up to 6×6×6, and a game to play
- [How to win at Chomp](https://georgeyanceyjr-hash.github.io/chomp-fast/how-to-win.html): simple tricks, and why the first player can always win
- [Other kinds of Chomp](https://georgeyanceyjr-hash.github.io/chomp-fast/other-kinds.html): divisors, 3D, endless boards, graphs and sets
- [Open problems](https://georgeyanceyjr-hash.github.io/chomp-fast/open-problems.html): what nobody knows yet, and where it is asked
- [P-position counts up to 24×24](https://georgeyanceyjr-hash.github.io/chomp-fast/counts.html): how many there are on each square board
- Every P-position, to download:
  - [**21×21**](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v13): 1,825,627,339 positions, 4.4 GB in 3 parts
  - [**20×20**](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20): 451,253,296 positions, 1.1 GB in one file
  - [How to use them](https://georgeyanceyjr-hash.github.io/chomp-fast/catalogs.html): unpack one, look up a board, or make your own
- [Every version so far](https://georgeyanceyjr-hash.github.io/chomp-fast/history.html): what each one solved, and how long it took
- [Credits](https://georgeyanceyjr-hash.github.io/chomp-fast/credits.html): who first published each board, and how credit works

## Run it yourself

```sh
make
./chomp 20 20 12              # width, height, workers: count them
./chomp 20 20 12 out.bin      # write them all to a file
./chomp 13 13 12 openings     # every winning first bite, for every rectangle
./chomp3d 5 5 5 12 openings   # the same in 3D: layers, rows, columns, workers
```

You need a C++17 compiler. `make check` tests your build.

## Get in touch

Working on Chomp too? Found a new double, a mistake, or an earlier source? Email [george.yanceyjr@gmail.com](mailto:george.yanceyjr@gmail.com?subject=Chomp) or [open an issue](https://github.com/georgeyanceyjr-hash/chomp-fast/issues/new). New results are welcome, and you'll be credited.

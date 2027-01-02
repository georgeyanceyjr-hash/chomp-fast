<p align="center">
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/"><picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/logo-dark.svg">
    <img src="docs/assets/logo-light.svg" width="560" alt="chomp-fast website">
  </picture></a>
</p>

<p align="center"><b><a href="https://georgeyanceyjr-hash.github.io/chomp-fast/">Go to the website →</a></b></p>

<p align="center"><b>The P-position finder.</b><br>
Every P-position in <a href="https://en.wikipedia.org/wiki/Chomp">2D Chomp</a>, on every board up to 24×24.<br>
Every P-position in <a href="https://en.wikipedia.org/wiki/Chomp#Generalisations_of_Chomp">3D Chomp</a>, on every block up to 6×6×6.<br>
Every winning first bite we can find in <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/higher-dimensions.html">4D and up</a>.</p>

<p align="center"><b>New in 2D:</b> <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html#203x7">203×7</a> is a double. Dec 29, 2026<br>
<b>New in 3D:</b> <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/doubles-3d.html#20x6x2">20×6×2</a> is a quintuple. Dec 28, 2026<br>
<b>New in 4D:</b> <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/doubles-4d.html#9x4x2x2">9×4×2×2</a> is a quadruple. Jan 1, 2027</p>

<p align="center">
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-grid-wide-dark.svg"><img src="docs/assets/card-grid-wide-light.svg" width="99%" alt="Open the grid: every known winning first bite, in 2D, 3D and up"></picture></a>
  <br>
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-doubles-dark.svg"><img src="docs/assets/card-doubles-light.svg" width="49%" alt="Open Two or More: every board and block with two or more winning first bites"></picture></a>
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/play.html"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-play-dark.svg"><img src="docs/assets/card-play-light.svg" width="49%" alt="Play Chomp in 2D or 3D, against the bot or a friend"></picture></a>
  <br>
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/gallery.html"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-p-dark.svg"><img src="docs/assets/card-p-light.svg" width="49%" alt="P-position gallery, in 2D, 3D and up"></picture></a>
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/most-bites.html"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-n-dark.svg"><img src="docs/assets/card-n-light.svg" width="49%" alt="N-position gallery, in 2D, 3D and up"></picture></a>
</p>

<p align="center">
  <a href="https://github.com/georgeyanceyjr-hash/chomp-fast/actions/workflows/check.yml"><img src="https://github.com/georgeyanceyjr-hash/chomp-fast/actions/workflows/check.yml/badge.svg" alt="check"></a>
</p>

## How fast?

| Board | Time | P-positions |
|---|---:|---:|
| 18×18 | 0.35 s | 37,993,832 |
| 19×19 | 1.4 s | 146,561,777 |
| 20×20 | 4.8 s | 451,253,296 |
| 21×21 | 20 s | 1,825,627,339 |
| 22×22 | 1 min 18 s | 5,943,237,416 |
| 23×23 | 5 min 12 s | 21,852,642,965 |
| 24×24 | 28 min 18 s | 71,209,164,430 |

| Block | Time | P-positions |
|---|---:|---:|
| 4×4×4 | 0.003 s | 19,675 |
| 5×5×5 | 0.11 s | 10,946,601 |
| 6×6×6 | 6 min 56 s | 34,634,920,805 |

Counting only, on an Apple M4 Pro with 12 workers and 24 GB of memory. 24×24 is too big for that much memory, so it also used 28 GB of disk. [All the timings](https://georgeyanceyjr-hash.github.io/chomp-fast/timings.html).

**About 130 times faster than our older solver, Forward Sieve.** With both writing every 20×20 position to disk on the same Mac, it took 11 min 28 s and Trident took 5.3 s.

**From trial division, to the sieve of Eratosthenes, to a stamp.** Our first solvers worked like trial division: take each board and test it against
the P-positions found so far. Forward Sieve worked like Eratosthenes: take each P-position and cross out every board that leads to it.
Block Sieve builds a whole pattern of crossings-out at once and stamps it onto hundreds of boards at a time.

**Trident adds two more methods, and picks the best one for each shape.** **Gap Sieve** is for long 2D boards with up to 10 rows. Once the other rows are set,
at most one length of the longest row gives a P-position, so it only looks for that one.
**Stack Sieve** is for 3D. It treats a block as a stack of flat boards, and solves the top layers of many blocks at a time. [How it works →](https://georgeyanceyjr-hash.github.io/chomp-fast/how-it-works.html)

**The code is free to use**, under the [MIT license](LICENSE). [Get Trident, for 2D and 3D →](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v15)

## More about Chomp

- [Chomp in 2D](https://georgeyanceyjr-hash.github.io/chomp-fast/chomp-2d.html): the best of flat boards, all in one place
- [Chomp in 3D](https://georgeyanceyjr-hash.github.io/chomp-fast/chomp-3d.html): the same for blocks of cubes
- [Chomp in higher dimensions](https://georgeyanceyjr-hash.github.io/chomp-fast/higher-dimensions.html): 4D blocks, hypercubes, and who solved them
- [P-position counts](https://georgeyanceyjr-hash.github.io/chomp-fast/counts.html): for thousands of boards, in 2D and 3D
- [Patterns in the winning bites](https://georgeyanceyjr-hash.github.io/chomp-fast/patterns.html): what's proven, and what we've only seen
- [Open and answered problems](https://georgeyanceyjr-hash.github.io/chomp-fast/open-problems.html): what nobody knows yet, and what has been worked out
- [Infinite Chomp](https://georgeyanceyjr-hash.github.io/chomp-fast/infinite-chomp.html): who wins on boards that go on forever
- [Chomp on graphs and sets](https://georgeyanceyjr-hash.github.io/chomp-fast/graphs-and-sets.html): the same game with dots, lines and letters
- [A history of Chomp](https://georgeyanceyjr-hash.github.io/chomp-fast/chomp-history.html): who found what, from 1952 to today
- [Papers and links](https://georgeyanceyjr-hash.github.io/chomp-fast/best-of-chomp.html): the best ones about Chomp
- [Chomp OEIS](https://georgeyanceyjr-hash.github.io/chomp-fast/chomp-oeis.html): the 31 Chomp sequences in the OEIS
- [Credits](https://georgeyanceyjr-hash.github.io/chomp-fast/credits.html): who first published each board, and how credit works
- Every P-position, to download:
  - [**21×21**](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v13): 1,825,627,339 positions, 4.4 GB in 3 parts
  - [**20×20**](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20): 451,253,296 positions, 1.1 GB in one file
  - [**5×5×5**](https://georgeyanceyjr-hash.github.io/chomp-fast/play/chomp_5x5x5.bin.gz): 10,946,601 positions in 3D, 39 MB in one file
  - [How to use them](https://georgeyanceyjr-hash.github.io/chomp-fast/catalogs.html): unpack one, look up a board, or make your own
- The grids and counts, to download:
  - [**The 2D grid**](https://georgeyanceyjr-hash.github.io/chomp-fast/grid-2d.csv): every known winning first bite on 117,811 boards, 4.3 MB
  - [**The 3D grid**](https://georgeyanceyjr-hash.github.io/chomp-fast/first-moves-3d.csv): every known winning first bite on 596 blocks, 32 KB
  - [**4D and up**](https://georgeyanceyjr-hash.github.io/chomp-fast/higher-dimensions.csv): winning first bites and P-position counts for 65 blocks, 6 KB
  - [**P-position counts**](https://georgeyanceyjr-hash.github.io/chomp-fast/p-counts.csv): 115,199 boards and blocks, 2.3 MB

## Run it yourself

```sh
make
./chomp 20x20                 # count the P-positions
./chomp 20x20 --out all.bin   # write them all to a file
./chomp 13x13 --openings      # every winning first bite, for every board that fits
./chomp 400x5 --openings      # long boards work too
./chomp 5x5x5 --openings      # and 3D
./chomp --help                # everything else
```

It picks the fastest method for the shape, and uses all your cores. You need a C++17 compiler. `make check` tests your build.

## Get in touch

Working on Chomp too? Found a new double, a mistake, or an earlier source? Email [george.yanceyjr@gmail.com](mailto:george.yanceyjr@gmail.com?subject=Chomp) or [open an issue](https://github.com/georgeyanceyjr-hash/chomp-fast/issues/new). New results are welcome, and you'll be credited.

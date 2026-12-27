# Credits

| Who | Boards on the grid | Doubles and triple |
|---|---:|---:|
| [Frederik Schuh, 1952](https://aeb.win.tue.nl/games/chomp.html#:~:text=These%20cases%20were%20already%20given%20in%20Schuh) | 1 or 2 rows, squares |  |
| [Ken Thompson and M. Beeler, 1970s](https://aeb.win.tue.nl/games/chomp.html#:~:text=Ken%20Thompson%20from%20Bell%20Labs%20and%20M.%20Beeler) | 1 | 1 |
| [David Gale, 1974](https://doi.org/10.2307/2319446) | 99 |  |
| [Elwyn Berlekamp, John Conway and Richard Guy, *Winning Ways*, 1982](https://en.wikipedia.org/wiki/Winning_Ways_for_Your_Mathematical_Plays) | 11 |  |
| [Doron Zeilberger, 2001](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimhtml/chomp.html) | 83 |  |
| [Andries Brouwer, 2004](https://aeb.win.tue.nl/games/chomp.html) | 89,816 |  |
| [Shalosh B. Ekhad and Doron Zeilberger, 2018](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimhtml/chompc.html) | 43 | 4 |
| [Taichi Kitajima, 2025](https://github.com/Kitatai/chomp-memoized-search) | 79 | 6 |
| [Arnav Garg, 2026](https://doi.org/10.5281/zenodo.19543928) | 2,480 |  |
| [Jaideep Sai Padhi, August 2026](https://arxiv.org/abs/2608.11290) | 410 | 11 |
| [Taichi Kitajima, December 2026](https://github.com/Kitatai/chomp-forward-sieve) | 1,041 | 21 |
| [The chomp-fast project, December 2026](https://github.com/georgeyanceyjr-hash/chomp-fast) | 55 | 4 |

See the boards on [the grid](https://georgeyanceyjr-hash.github.io/chomp-fast/) and [the doubles page](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html).

## How credit works

A rectangle is credited to whoever first **published its winning bites**, or a table they can be read straight from. Saying it was solved is not enough, and the results have to be online where anyone can check them now. The only exceptions are the historical sources: Schuh, Gale, *Winning Ways*, and Thompson and Beeler. If older results turn up again and can be checked, we'll update the credit.

- **Brouwer.** The 2005 paper by Brouwer, Horváth, Molnár-Sáska and Szabó says the three-row boards were solved, but does not list the bites. The credit is for the full lists on [Andries Brouwer's Chomp page](https://aeb.win.tue.nl/games/chomp.html), in files dated December 2004. They have every board up to 89,999 columns, and only some of the boards past that, so the grid stops there.
- **Garg.** Four rows up to 500 columns come from his [April 2026 data](https://doi.org/10.5281/zenodo.19543929). His [data up to 3000 columns](https://doi.org/10.5281/zenodo.25305142) came out on 17 December, so 1001 to 3000 are his too. Kitajima had listed the bites for 501 to 1000 on 3 December.
- **13×6.** [Science News](https://www.sciencenews.org/article/chaotic-chomp) said in 2006 that it has two winning first bites, without giving them or naming who found them.
- **O'Gorman.** Kevin O'Gorman [solved every board up to 16×16 in 2013](https://doi.org/10.3233/ICG-2013-36104). The article does not list the bites. It says the solutions were on his website, which is no longer online, so they cannot be checked and are not credited here.
- **Sun.** Xinyu Sun wrote [a program for any number of rows](https://doi.org/10.5281/zenodo.7590149) in 2002, and put some results on his website. That page is no longer online, so they cannot be checked and are not credited here.
- **Size limit.** We don't keep results past 100,000 columns.
- **The historical sources (1982 and earlier).** We have not seen all of the originals. These credits rest on what later papers say about them.

## The best of Chomp

**Start here**
- [Andries Brouwer's Chomp page](https://aeb.win.tue.nl/games/chomp.html): the best overview, with three-row tables and history.
- [Mathematical mysteries: Chomp](https://plus.maths.org/content/mathematical-mysteries-chomp), Helen Joyce, 2001: a friendly introduction.
- [Chaotic Chomp](https://www.sciencenews.org/article/chaotic-chomp), Science News, 2006: the story of the research, for everyone.
- [Wikipedia](https://en.wikipedia.org/wiki/Chomp) and [MathWorld](https://mathworld.wolfram.com/Chomp.html).

**Where it began**
- Frederik Schuh, *Spel van delers* (The game of divisors), Nieuw Tijdschrift voor Wiskunde 39 (1952), 299–304. The same game, played with the divisors of a number. We could not find it online.
- Martin Gardner gave the game its name in Scientific American, January 1973.
- David Gale, [A curious Nim-type game](https://doi.org/10.2307/2319446), American Mathematical Monthly 81 (1974), 876–879. He reinvented it as a chocolate bar and showed that the first player can always win.
- Berlekamp, Conway and Guy, *Winning Ways* (1982), with an early table of winning bites.

**Results and data**
- [Ekhad and Zeilberger](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimhtml/chompc.html): all the winning bites up to 14×14, with two challenges. The second was solved in 2026. The first, a 1001×1003 board, is still open.
- [Kitajima's survey](https://github.com/Kitatai/chomp-forward-sieve): the widest survey of first bites, from a solver based on our Forward Sieve. His [2025 solver](https://github.com/Kitatai/chomp-memoized-search) covered every board up to 20×20.
- [Padhi's search](https://github.com/jaideepsaipadhi/chomp-three-winning-moves): the one that found 42×10.
- [Garg's four-row data](https://doi.org/10.5281/zenodo.19543928), up to 3,000 columns, and [his solver](https://github.com/gargarnav/chomp-4xn).
- Number sequences for three rows in the OEIS: [A029900](https://oeis.org/A029900) and [A029901](https://oeis.org/A029901).

**Papers**
- Zeilberger, [Three-rowed Chomp](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimhtml/chomp.html) (2001), with a [table of winning positions](https://sites.math.rutgers.edu/~zeilberg/tokhniot/oChomp115).
- Sun, [Improvements on Chomp](https://doi.org/10.5281/zenodo.7590149) (2002): more than three rows.
- Byrnes, [Poset game periodicity](https://emis.univie.ac.at/journals/INTEGERS/papers/dg3/dg3.pdf) (2003).
- Zeilberger, [Chomp, recurrences and chaos(?)](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimhtml/byrnes.html) (2003).
- Brouwer, Horváth, Molnár-Sáska and Szabó, [On three-rowed Chomp](https://emis.univie.ac.at/journals/INTEGERS/papers/fg7/fg7.pdf) (2005).
- Friedman and Landsberg, [Renormalizing Chomp](https://core.ac.uk/download/70970358.pdf) (2007).
- O'Gorman, [Chomp solver software is released](https://doi.org/10.3233/ICG-2013-36104) (2013): every board up to 16×16.
- Garg, [Structural results for 4×n Chomp](https://arxiv.org/abs/2604.25952) (2026).
- Sheiner, [Unique winning opening move in three-row Chomp](https://arxiv.org/abs/2605.23837) (2026).
- Padhi, [Solutions to five challenge problems](https://arxiv.org/abs/2608.11290) (2026).

Know of an earlier source, or a good page we've missed? Email [george.yanceyjr@gmail.com](mailto:george.yanceyjr@gmail.com?subject=Chomp) or [open an issue](https://github.com/georgeyanceyjr-hash/chomp-fast/issues/new).

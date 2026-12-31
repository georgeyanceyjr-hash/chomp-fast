# Open and answered problems in Chomp

What nobody knows yet, and what somebody has worked out.

# Open

**Winning bites**
- **What wins on a 1001×1003 board?** Ekhad and Zeilberger promise a $500 donation to the [OEIS](https://oeis.org) for the answer. [The grid](https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html) isn't close: for boards that aren't long and thin, 31×19 and 24×24 are about as far as anyone has got. [Their challenge](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimhtml/chompc.html)
- **Is there another triple?** [42×10](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html#42x10) is the only flat board known with three winning first bites. Nobody knows where the next one is, or whether there are infinitely many. In 3D they are [much more common](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles-3d.html). [Padhi, section 4.7](https://arxiv.org/abs/2608.11290)
- **Do doubles like to sit side by side?** [29×7](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html#29x7) and [30×7](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html#30x7) are both doubles, and so are [22×8](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html#22x8) and [23×8](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html#23x8). On our grid it looks like luck, but nobody has proved it. [Padhi, section 4.7](https://arxiv.org/abs/2608.11290)
- **Can a board with 4 or 5 rows be a double?** There are none up to 12,000 columns with 4 rows, or 1,600 columns with 5. [The grid](https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html) · [Padhi, section 4.5](https://arxiv.org/abs/2608.11290)
- **Can a board that's taller than it is wide have a winning bite in row 2?** We've never seen it on a board with two or more columns, and we've checked more than 115,000. If it can't happen, then (3,2) is the only winning bite on every board in [our logo's pattern](https://georgeyanceyjr-hash.github.io/chomp-fast/patterns.html#same-bite). [The pattern](https://georgeyanceyjr-hash.github.io/chomp-fast/patterns.html#row-2)
- **Where else does the far corner win?** With three or more rows and columns, biting off only the far corner wins on [11×6](https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html#11x6), [15×6](https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html#15x6) and [27×6](https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html#27x6). We know of no others.

**Three and four rows**
- **Is there a fast way to spot a P-position with three rows?** Zeilberger calls this the "BIG PROBLEM". [Chomp, recurrences and chaos(?), 2003](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimPDF/byrnes.pdf)
- **Why do three-row winning bites always land in the same two places?** On long boards the bite is about 59% of the way along in row 2, or about 71% in row 3. Friedman and Landsberg explained it with physics in 2007, but nobody has proved that it stays that way. [Brouwer and others, sections 8.4 and 8.6](https://doi.org/10.5281/zenodo.7727233) · [Friedman and Landsberg](https://core.ac.uk/download/70970358.pdf)
- **What shapes do four-row P-positions take?** They seem to fall into two families, and nobody knows a rule for which one comes next. [Garg, sections 4.7 and 8](https://arxiv.org/abs/2604.25952)

**Bigger questions**
- **Who wins 3D Chomp on a block that goes on forever in all three directions?** David Gale asked this one and offered a prize, now listed as $300. Even a 3×3 block that goes on forever in one direction is unsolved. [Unsolved problems in combinatorial games, D1](https://library.slmath.org/books/Book71/files/GONC6-04.pdf) · [What's known so far, by calr3](https://github.com/calr3/transfinite-chomp-wxwxw)
- **Can a computer always find a winning bite quickly, however big the board?** Every way we know slows down fast. Each time a square gets one bigger, [our solver](https://georgeyanceyjr-hash.github.io/chomp-fast/timings.html) takes about four times as long. [Soltys and Wilson, 2011](https://doi.org/10.1007/s00224-010-9254-y)

# Answered

**1974**
- **Can whoever goes first always win?** Yes, on every board bigger than one square. David Gale's proof is only a few lines long, and it doesn't say where to bite. [The proof](https://georgeyanceyjr-hash.github.io/chomp-fast/chomp-history.html#the-proof) · [Gale's article](https://doi.org/10.2307/2319446)

**1970s**
- **Is there always just one winning first bite?** No. Ken Thompson and M. Beeler found the first double, [10×8](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html#10x8). [Brouwer's page](https://aeb.win.tue.nl/games/chomp.html) · [All the doubles](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html)

**2003**
- **Do the P-positions with three rows follow a pattern?** Yes. Keep the shortest row the same, and from some point on the gap between the other two repeats. Steven Byrnes proved it in high school. [Poset game periodicity](https://doi.org/10.5281/zenodo.7608972) · [How it looks](https://georgeyanceyjr-hash.github.io/chomp-fast/patterns.html)

**2017**
- **In the game of sets, does naming every letter always win?** No. Gale and Neyman thought so, and it's true up to 6 letters. It fails with 7. [Brouwer and Christensen](https://arxiv.org/abs/1702.03018) · [The game of sets](https://georgeyanceyjr-hash.github.io/chomp-fast/other-kinds.html)

**2018**
- **Does biting off only the far corner always lose, with three or more rows and columns?** No. Gale thought so, but that bite wins on [11×6](https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html#11x6). [Ekhad and Zeilberger's table](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimhtml/chompc.html) · [Gale's guess, section 7.2](https://doi.org/10.5281/zenodo.7727233)

**2026**
- **Can a board with 3 rows be a double?** No. Erez Sheiner proved that it always has exactly one winning first bite. [Sheiner](https://arxiv.org/abs/2605.23837)
- **Can three first bites win?** Yes, on [42×10](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html#42x10). Jaideep Sai Padhi found it, and met Ekhad and Zeilberger's second challenge, which came with a promised $100 donation to the [OEIS](https://oeis.org). [Padhi](https://arxiv.org/abs/2608.11290)

Know one we've missed, or solved one? Email [george.yanceyjr@gmail.com](mailto:george.yanceyjr@gmail.com?subject=Chomp) or [open an issue](https://github.com/georgeyanceyjr-hash/chomp-fast/issues/new).

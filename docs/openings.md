# Rectangles with more than one winning first bite

Most full rectangles that have been searched have exactly one winning first bite. These 40 have at least two.
Sizes are columns × rows, and bites are (column,row) counted from the poison at (1,1). Flipped copies are listed once.

| Rectangle | All winning first bites | Block Sieve |
|---|---|:---:|
| 13×6 | (12,4), (9,5) | ✓ |
| 93×6 | (52,2), (39,3) |  |
| 29×7 | (25,6), (20,7) | ✓ |
| 30×7 | (21,4), (20,5) | ✓ |
| 57×7 | (42,3), (26,4) |  |
| 143×7 | (111,5), (110,6) |  |
| 10×8 | (9,4), (6,5) | ✓ |
| 22×8 | (9,2), (7,3) | ✓ |
| 23×8 | (18,7), (16,8) | ✓ |
| 73×8 | (66,6), (57,7) |  |
| 83×8 | (55,6), (48,7) |  |
| 89×8 | (40,4), (35,5) |  |
| 101×8 | (56,4), (54,5) |  |
| 10×9 | (8,7), (5,9) | ✓ |
| 26×9 | (11,2), (10,4) | ✓ |
| 14×10 | (13,5), (9,7) | ✓ |
| 29×10 | (16,6), (12,8) | ✓ |
| 33×10 | (23,7), (18,9) | ✓ |
| 35×10 | (24,7), (21,8) | ✓ |
| **42×10** | (36,5), (30,7), (26,8) | ✓ |
| 18×11 | (17,9), (16,10) | ✓ |
| 20×11 | (5,3), (3,5) | ✓ |
| 25×11 | (19,4), (7,6) | ✓ |
| 33×11 | (18,4), (15,5) | ✓ |
| 37×11 | (21,2), (9,3) | ✓ |
| 13×12 | (11,10), (9,11) | ✓ |
| 20×12 | (11,6), (4,11) | ✓ |
| 24×12 | (20,8), (17,9) | ✓ |
| 45×12 | (23,6), (18,8) |  |
| 16×13 | (6,5), (5,11) | ✓ |
| 20×13 | (19,10), (16,11) | ✓ |
| 22×13 | (12,7), (9,8) | ✓ |
| 26×13 | (23,10), (19,11) | ✓ |
| 31×13 | (14,2), (9,4) | ✓ |
| 16×14 | (12,3), (10,9) | ✓ |
| 23×14 | (14,6), (12,7) | ✓ |
| 29×15 | (25,10), (17,14) | ✓ |
| 30×15 | (10,5), (9,6) | ✓ |
| 23×17 | (21,10), (14,11) | ✓ |
| 22×19 | (14,7), (10,8) | ✓ |

✓ means Block Sieve recomputed every opening of that rectangle and agreed. The rest come from earlier searches in this project; most are too long for Block Sieve's 56-symbol limit.

Block Sieve has checked every rectangle that fits in one of these boxes, either way up: 42×10, 37×11, 31×13, 30×15, 23×17, 22×19, 21×21. It found no others there.
42×10 is the only one known here with three. It was [found by Jaideep Sai Padhi](https://github.com/jaideepsaipadhi/chomp-three-winning-moves), and this project reproduced it independently.

To list them yourself: `./chomp 42 10 12 openings 30 | awk 'NF>2'`

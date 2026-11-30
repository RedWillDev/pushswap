*This project has been created as part of the 42 curriculum by julasne, redazzou.*

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks (`a` and `b`) and a limited set of
operations (`sa sb ss pa pb ra rb rr rra rrb rrr`). The program prints on stdout the list of
operations that sorts stack `a` in ascending order (smallest on top).

The binary embeds four strategies, selectable at runtime:

| Flag | Strategy | Class (in number of operations) |
|------|----------|---------------------------------|
| `--simple` | Min extraction (selection sort) | O(n²) |
| `--medium` | Chunk sort with √n chunks | O(n√n) |
| `--complex` | LSD radix sort on ranks | O(n log n) |
| `--adaptive` (default) | Picks one of the above from the measured disorder | see below |

`--bench` prints metrics on stderr after sorting (disorder, strategy and class, total
operations, count per operation type).

## Instructions

```sh
make                # builds libft then push_swap (cc -Wall -Wextra -Werror)
./push_swap 2 1 3 6 5 8
./push_swap --complex "4 67 3 87 23"
./push_swap --bench $(shuf -i 0-9999 -n 500) > /dev/null
make clean / make fclean / make re
```

- No argument: prints nothing.
- Invalid input (non-integer, out of `int` range, duplicate, empty argument, unknown or repeated
  flag): prints `Error\n` on stderr.
- Flags must come before the numbers. Numbers can be given as separate arguments or in one
  quoted string.
- An already sorted input prints no operation.

## Algorithms

All values are first replaced by their rank (`normalize`), so every algorithm works on indexes
`0..n-1`.

### Disorder

Before any move, `compute_disorder` counts every pair `(i, j)` with `i < j` and
`a[i] > a[j]`, divided by the number of pairs. 0 = sorted, 1 = reversed.

### Simple: O(n²)

Repeatedly bring the minimum of `a` to the top with the shortest rotation direction (`ra` or
`rra`), push it to `b`, until 3 elements remain (or `a` is already sorted). The last 3 are sorted
with at most 2 operations (`sort_three`), then everything is pushed back with `pa`.
Each extraction costs at most n/2 rotations, so the total is O(n²). Space: O(1) extra.
3 numbers: ≤ 2 operations, 5 numbers: ≤ 10 operations.

### Medium: O(n√n)

Chunk size `k = ⌈√n⌉`. Elements of `a` whose rank is in the current window `[i, i + k]` are
pushed to `b` (the lowest ones are rotated to the bottom of `b`), others are rotated. Then the
maximum of `b` is brought to the top with the shortest rotation and pushed back to `a`.
Each pass over `a` is O(n) and there are about √n windows, and bringing back each maximum costs
O(√n) on average because `b` is roughly ordered by chunk: O(n√n). Space: O(1) extra.

### Complex: O(n log n)

LSD radix sort on the binary ranks: for each bit (log₂ n bits), every element of `a` is either
pushed to `b` (bit = 0) or rotated (bit = 1), then `b` is emptied back to `a`.
At most 2n operations per bit, so O(n log n). Space: O(1) extra.

### Adaptive

| Condition | Method | Class |
|-----------|--------|-------|
| fewer than 10 numbers | Simple | O(n²) with n < 10, i.e. constant |
| disorder < 0.2 | Simple | O(n²) |
| 0.2 ≤ disorder < 0.5 | Medium | O(n√n) |
| disorder ≥ 0.5 | Complex | O(n log n) |

Rationale:
- Under 10 numbers, min extraction plus `sort_three` gives the fewest operations, and the bound
  does not matter at that size.
- With a low disorder, most elements are already close to their place, so the minimum is
  almost always near the top: min extraction costs only a few rotations per element, and stops
  as soon as `a` is sorted.
- In the middle zone, chunks keep the number of rotations low.
- With a high disorder, radix sort has a fixed, predictable cost of `n × bits` operations.

## Results (measured)

| Input | Average | Max | Subject limit |
|-------|---------|-----|---------------|
| 3 numbers (all permutations) | | 2 | 3 |
| 5 numbers (all permutations) | | 10 | 12 |
| 100 random, default | ~800 | 1084 | < 2000 (good < 1500) |
| 500 random, default | ~5700 | 6784 | < 12000 (good < 8000) |

## What was patched

The original code did not compile and did not follow the subject. Changes, kept as close as
possible to the original code:

- **Build**: `t_stack` was defined both in `push_swap.h` and `libft/libft.h` (redefinition
  error). It is now only in `libft.h`. Removed a double `;` in `libft.h`. The libft Makefile now
  uses `cc` like the subject requires.
- **Medium sort**: `pb(a, b)` had its arguments swapped (`pb` takes `b` first), so nothing was
  pushed and `--medium` looped forever. Fixed to `pb(b, a)`.
- **Square root**: `erreur -= erreur` always set the error to 0, so Newton stopped after one
  step and the chunk size was n/2 instead of √n. Fixed to `erreur = -erreur`.
- **Disorder + adaptive**: added `compute_disorder` and `is_sorted` (`srcs/algos/adaptive.c`)
  and `select_strategy` (`srcs/parsing/strategy.c`). Before, `--adaptive` and the default
  always ran radix.
- **Sorted input**: nothing is printed when the input is already sorted.
- **Simple sort**: stops extracting at 3 elements and uses `sort_three`, and stops early if `a`
  is sorted.
- **`--bench`**: the flag was parsed but did nothing. Added an operation counter
  (`srcs/bench/count.c`, a `static` array inside a function, no global variable) and the
  stderr report (`srcs/bench/bench.c`).
- **Norm**: `main` and `check_overflow_and_dup` were over 25 lines and were split
  (`sort_stack`, `check_overflow`). Removed the commented test code at the end of `o2n.c` and
  `radixsort.c`.

## Tests performed

Run in Debian (cc, valgrind, norminette 3):

- `norminette`: all files OK (libft included).
- `make` with `-Wall -Wextra -Werror`: no warning, no relink on a second `make`, `clean`,
  `fclean`, `re` work.
- 27 error cases (`1 a`, `1 1`, `2147483648`, `-2147483649`, `""`, `" "`, `0 -0`, `1.5`,
  `--foo 1`, repeated flags...): `Error` on stderr, nothing on stdout.
- No argument, flags only, single number, sorted inputs: no output.
- Every permutation of 1 to 6 numbers with each of the 5 modes, checked by a checker.
- 60 random inputs of 100 and 25 of 500 per mode, all sorted (checker) and under the limits.
- Adaptive: near-sorted, medium-disorder and random inputs, checked that `--bench` shows the
  right regime, the exact disorder, and the real operation count; fewer than 10 numbers always
  use Simple.
- valgrind on valid, invalid, bench and 500-number inputs: no leak, no error.

## Resources

- [Push_swap subject](en.subject.pdf)
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort)
- [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)) for the disorder metric
- [Newton's method for square roots](https://en.wikipedia.org/wiki/Methods_of_computing_square_roots)

### AI usage

AI was used to review the code against the subject and the Norm, find the bugs listed above,
write the fixes for the bench mode, adaptive selection and `sort_three`, build an external test
script (checker simulation, error cases, valgrind), and write this README. All changes were
tested and should be reviewed by both learners before defense.

## Contributions

- julasne: parsing, stack operations, simple, medium and radix algorithms.
- redazzou: to be completed by the team.

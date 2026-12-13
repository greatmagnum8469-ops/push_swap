*This project has been created as part of the 42 curriculum by paprathu, hzheng2.*

# push_swap

## Description

`push_swap` is a C program that generates a sequence of operations to sort a list of unique integers in ascending order using two stacks, `a` and `b`.

At the beginning, all input values are in Stack A and Stack B is empty. The program must sort Stack A using only the operations allowed by the project subject. The objective is to produce a valid sequence while keeping the number of operations as low as possible.

This implementation includes four strategy modes:

| Strategy | Technique | Complexity class |
|---|---|---:|
| `--simple` | Repeated minimum extraction | $O(n^2)$ |
| `--medium` | Chunk-based sorting | $O(n\sqrt{n})$ |
| `--complex` | Binary radix sorting | $O(n\log n)$ |
| `--adaptive` | Selects a strategy using the initial disorder | Depends on the disorder regime |

When no strategy selector is supplied, the program uses `--adaptive`.

## Features

- Accepts integers as separate command-line arguments or as space-separated values in a quoted argument.
- Rejects invalid integer syntax, values outside the `int` range, and duplicate values.
- Assigns each value a rank from `0` to `n - 1` while preserving its relative order.
- Implements the 11 permitted Push_swap operations.
- Records operations before printing them.
- Provides optional benchmark statistics with `--bench`.
- Provides an optional stack display with `--print-stack`.

## Instructions

### Requirements

- C compiler (`cc`)
- `make`

### Compilation

Clone the repository and compile the executable using `make`:

```sh
make
```

The Makefile compiles with `-Wall -Wextra -Werror`.

Available Makefile targets:

```sh
make        # Compile the program
make clean  # Remove object files
make fclean # Remove object files and the executable
make re     # Rebuild from scratch
```

### Usage

```sh
./push_swap [strategy] [--bench] [--print-stack] [integers...]
```

Examples:

```sh
./push_swap 4 67 3 87 23
./push_swap "4 67 3 87 23"

./push_swap --simple 5 4 3 2 1
./push_swap --medium 4 67 3 87 23
./push_swap --complex 4 67 3 87 23
./push_swap --adaptive 4 67 3 87 23
```

The first input value is the top of Stack A. The generated operations are printed to standard output, one operation per line. An already sorted input requires no operations.

To verify the result with the 42 checker:

```sh
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker_linux $ARG
```

The checker prints `OK` for a valid sorted result.

### Benchmark mode

Use `--bench` to print statistics to standard error while keeping the operation sequence on standard output:

```sh
ARG="4 67 3 87 23"

./push_swap --bench $ARG
./push_swap --bench $ARG 2> benchmark.txt
./push_swap --bench $ARG 2> benchmark.txt | ./checker_linux $ARG
```

The benchmark report contains:

- Initial disorder as a percentage with two decimal places.
- The requested strategy and its complexity class.
- Total number of generated operations.
- Individual counts for `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, and `rrr`.

Subject evaluation thresholds:

| Input size | Pass | Good | Excellent |
|---:|---:|---:|---:|
| 100 numbers | fewer than 2,000 operations | fewer than 1,500 | fewer than 700 |
| 500 numbers | fewer than 12,000 operations | fewer than 8,000 | fewer than 5,500 |

### Error handling

Invalid arguments, duplicate values, and integers outside the valid `int` range cause the program to print `Error` followed by a newline to standard error (`stderr`).

## Allowed operations

| Operation | Effect |
|---|---|
| `sa` | Swap the top two elements of Stack A |
| `sb` | Swap the top two elements of Stack B |
| `ss` | Perform `sa` and `sb` together |
| `pa` | Push the top element of B onto A |
| `pb` | Push the top element of A onto B |
| `ra` | Rotate A upward: its top element becomes its bottom element |
| `rb` | Rotate B upward: its top element becomes its bottom element |
| `rr` | Perform `ra` and `rb` together |
| `rra` | Reverse rotate A: its bottom element becomes its top element |
| `rrb` | Reverse rotate B: its bottom element becomes its top element |
| `rrr` | Perform `rra` and `rrb` together |

An operation that cannot be performed because a stack has too few elements has no effect, as specified by the subject.

## Algorithm design

### Rank indexing

After parsing, each input value receives an index based on its sorted position. The smallest value receives index `0`, the next smallest receives index `1`, and the largest receives index `n - 1`.

The original integer remains stored in its node. Sorting by index is equivalent to sorting by value, while providing a compact range from `0` to `n - 1` for the sorting algorithms.

### Disorder metric

The program calculates disorder from the original input before sorting begins by counting the number of inversions: pairs of positions $(i, j)$ where $i < j$ and $A[i] > A[j]$.

$$D = \frac{\text{number of inversions}}{n(n-1)/2}$$

For an input containing fewer than two values, disorder is set to `0`.

- $D = 0$: the input is already in ascending order.
- $D = 1$: the input is in descending order.
- Values between `0` and `1`: the fraction of pairs that are out of order.

### 1. Simple strategy — minimum extraction

**Implementation:** `sort_simple.c`, with small-input handling in `sort_small.c`.

The algorithm repeatedly finds the minimum value in Stack A, rotates it to the top using the shortest path (`ra` or `rra`), and pushes it to Stack B. When at most five values remain in A, the small-stack routine sorts them. All values in B are then pushed back to A.

For each extraction, finding the minimum requires scanning the remaining stack, and bringing it to the top requires at most a linear number of rotations. Repeating this across $n$ values yields an upper bound of $O(n^2)$ operations.

### 2. Medium strategy — chunk-based sorting

**Implementation:** `sort_medium.c`.

The algorithm divides the rank range into chunks with a width proportional to $\sqrt{n}$. It scans Stack A and pushes elements belonging to the current chunk range to Stack B, using rotations in B to maintain a rough butterfly/hourglass distribution. Once all elements are in B, it repeatedly locates the maximum rank in B, rotates it to the top via the shortest path (`rb` or `rrb`), and pushes it back to A (opportunistically placing the second-largest element with `sa` when advantageous).

### 3. Complex strategy — binary radix sort

**Implementation:** `sort_complex.c`.

The algorithm sorts the normalized rank indices bitwise, starting from the least significant bit (LSB). During each bit pass, elements in Stack A with a `0` at the current bit are pushed to Stack B (`pb`), while elements with a `1` are rotated within A (`ra`). It processes elements in B with a look-ahead check on the next bit before advancing to the next bit position, and finally returns any remaining elements from B to A.

Since the maximum rank is `n - 1`, there are $\lceil\log_2 n\rceil$ bit passes. Each pass processes at most $n$ elements, giving an upper bound of $O(n\log n)$ generated operations.

### 4. Adaptive strategy

**Implementation:** `sort_dispatch.c`.

The adaptive strategy computes the initial disorder $D$ before sorting and dispatches to the appropriate internal algorithm based on the disorder thresholds:

| Initial disorder | Selected method | Complexity class |
|---|---|---:|
| $D < 0.20$ | Simple | $O(n^2)$ |
| $0.20 \le D < 0.50$ | Medium | $O(n\sqrt{n})$ |
| $D \ge 0.50$ | Complex | $O(n\log n)$ |

Already sorted inputs, single-element inputs, and small stacks ($n \le 5$) are handled directly by the small-stack routine to minimize unnecessary operations.

### Small-input handling

**Implementation:** `sort_small.c`.

Dedicated logic handles small stacks ($n \le 5$). It uses direct swaps and rotations for 2–3 elements, and minimum extraction combined with the 3-element sort for 4–5 elements.

## Project structure

| File | Responsibility |
|---|---|
| `main.c` | Program entry point and execution flow |
| `parse.c`, `parse_utils.c` | Argument parsing, validation, disorder calculation, and node creation |
| `stack_init.c` | Stack initialization and rank assignment |
| `stack_ops.c`, `stack_utils.c` | Linked-list stack primitives |
| `ops_push.c`, `ops_reverse.c`, `ops_rotate.c`, `ops_swap.c` | Push_swap operations |
| `ops_log.c`, `ops_print.c` | Operation recording, printing, and cleanup |
| `stack_print.c` | Optional stack display |
| `sort_small.c`, `sort_utils.c` | Small-stack sorting and sorting helpers |
| `sort_simple.c` | Simple minimum-extraction strategy |
| `sort_medium.c` | Medium chunk-based strategy |
| `sort_complex.c` | Complex binary radix strategy |
| `sort_dispatch.c` | Strategy selection and dispatch |
| `bench.c`, `bench_info.c`, `bench_utils.c` | Benchmark statistics and output |
| `push_swap.h` | Shared types, structures, and function declarations |
| `Makefile` | Build rules |

## Team contributions

- **paprathu:** Implemented the stack primitives, sorting algorithms (`simple`, `medium`, `complex`, and `adaptive` dispatch), operation logging, benchmark reporting, and co-designed `push_swap.h`. Conducted memory-leak testing, edge-case validation, and code review.
- **hzheng2:** Implemented argument parsing, input validation, disorder metric calculation, and co-designed `push_swap.h`. Conducted integration testing, Norminette compliance checks, and code review.

## Resources

### Project specification and references

- 42 `push_swap` subject, version 1.1 — project rules, permitted operations, disorder metric, strategy complexity requirements, benchmark mode, and README requirements.
- Donald Knuth, *The Art of Computer Programming, Volume 3: Sorting and Searching* — background on sorting algorithms and algorithm analysis.
- [Big-O notation](https://en.wikipedia.org/wiki/Big_O_notation) — reference for asymptotic complexity.
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort) — background on digit- and bit-wise sorting.
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort) — background on repeated minimum selection.
- [Bucket sort](https://en.wikipedia.org/wiki/Bucket_sort) — background on grouping values into ranges.

### AI usage

AI tools were used as a development assistant throughout the project for brainstorming algorithmic approaches, analyzing operation complexity, assisting with code drafting and refactoring, debugging edge cases, and structuring this README. All generated suggestions were thoroughly reviewed, tested with Valgrind and the 42 checker, and validated for Norminette compliance by both contributors.
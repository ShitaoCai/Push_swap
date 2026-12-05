*This project has been created as part of the 42 curriculum by shicai, mde-rove.*

# Description

`push_swap` is a command-line program, which takes distinct signed integers and prints the stack operations needed to sort them in ascending order. The first integer starts at the top of stack A.
Stack B starts empty and serves as temporary storage. The goal is to put every
value back in A, smallest first, while keeping the move count low.

The stacks are doubly linked lists with pointers to both ends, so rotations in
either direction can relink nodes without shifting array elements. `main.c`
handles options and cleanup, `src/parsing/` validates input and builds stack A,
and `src/sorting/` chooses the moves. `src/operations/` applies and reports them.

# Instructions

Run `make` to build `push_swap` and the bundled Libft and `ft_printf` libraries.

```sh
make
./push_swap 3 1 4 2
./push_swap --medium --bench 3 1 4 2 | ./checker_Mac 3 1 4 2
./push_swap --count 3 1 4 2
```

Use `--simple`, `--medium` or `--complex` to force a strategy. `--adaptive` is the default. In normal mode, sorted input and no arguments produce no output. Invalid input prints `Error` and a
newline to stderr.

`--bench` keeps the move list on stdout and reports the initial disorder as a
percentage, the strategy used and its complexity, and the total and per-operation
counts on stderr. `--count` prints only the total on stdout. Use one output
flag per run and put all flags before the integers.

Use the supplied checker for your platform with the same integers in the same
order. It prints `OK` when A is sorted and B is empty.

# Sorting strategies

The complexity bounds below describe the number of printed stack operations.

## Simple strategy — selection sort

Find the smallest remaining value in A, rotate it to the top by the shorter
route, and push it to B. Stop when only the largest value remains in A, then
push every value back from B. Each extraction can take O(n) rotations, so the
strategy uses **O(n²)** moves and **O(1)** extra space beyond the stacks.

## Medium strategy — chunk sort

Give each value a rank, starting at zero for the smallest. Split the ranks into
chunks of about √n values. For each chunk, scan A once, pushing matching ranks
to B and rotating past the others. Then take the largest remaining rank from B
and push it back to A. Undoing B's rotations after each push keeps the rest of
the current chunk together.

There are O(√n) passes through A, and each return from B takes O(√n) moves.
Together that gives **O(n√n)** moves. Each node stores one rank, and the
strategy uses **O(1)** extra space beyond the node and stack storage. Rank
assignment compares values without generating stack moves.

## Complex Strategy - Binary Radix Sort

Give each value a rank, starting at zero for the smallest. Then sort by the bits of the rank, one bit per pass, starting from the least significant bit. On pass k, every element whose bit k is 1 is rotated to the bottom of A with `ra`, and every element whose bit k is 0 is pushed to B. Once A has been fully scanned, B is emptied back onto A with `pa`. Each pass is stable: elements keep their relative order within each group, because pushing to B and popping back reverses the order twice. After the pass for the highest bit of n - 1, the stack is sorted by rank, so the loop stops. This is checked by the disorder ratio before each pass, so the loop can stop earlier if the stack is already in order.

Each element is moved at most twice per pass, once by `ra` or `pb` and once by `pa`, so each pass uses at most **O(n)** moves. There are at most ⌈log₂ n⌉ passes, which gives **O(n log n)** moves in total. The rank assignment and the disorder ratio check compare values without generating stack moves. The strategy uses **O(1)** extra space beyond the node and stack storage.

## Adaptive strategy

Disorder is the fraction of pairs that appear in the wrong order. Adaptive
measures it before moving any nodes and returns immediately if it is zero.
Next, it checks whether rotating the minimum to the top would sort all of A.
If so, it uses the shorter rotation direction in **O(n)** moves.

Otherwise, the disorder score determines the strategy:

| Initial disorder | Strategy | Move bound |
| --- | --- | --- |
| Below 0.2 | Selection sort | O(n²) |
| 0.2 to below 0.5 | Chunk sort | O(n√n) |
| 0.5 and above | Radix sort | O(n log n) |

The two thresholds follow the project subject. The rotation check saves moves
on cyclically sorted inputs across all three ranges. It uses O(1) extra space.

# Contributions

## Shitao's Contribution

- Designed the doubly linked stacks and implemented all 11 operations, including
  handling for empty and single-element stacks.
- Developed the selection and chunk sorters, added node ranks, and maintained the
  top-level build.
- Worked on adaptive strategy selection, the rotation shortcut, and shared move
  reporting for `--bench` and `--count`.

## Miko's Contribution

- Built `argument_checker` to validate each argument as an integer within `INT_MIN` to `INT_MAX`, rejecting inputs like `--4`, `+-5`, `8x`, and empty strings. Returns `LLONG_MIN` on failure.
- Used `long long` for portability, since `long` is only 32 bits on Windows.
- Built the stack from the arguments, rejecting duplicates and freeing all memory on error.
- Wrote the disorder check, using `long long` and `double` so large stacks don't overflow or truncate the ratio.
- Implemented the LSD radix sort `complex_sort`: ranks each element, then sorts by one bit per pass.
- Left the disorder check unguarded against `NULL` stacks, so a caller error crashes visibly instead of returning a wrong result.

# Resources

- [42 push_swap subject](push_swap.pdf) — operation rules, evaluation requirements,
  and performance benchmarks.
- Manual pages `man 2 write`, `man 3 malloc`, and `man 1 make` — output,
  memory allocation, and build rules.

## AI usage

ChatGPT and Codex were used to explain sorting and complexity, simulate chunk
sorting, and assist with parts of the chunk and adaptive sorters, move reporting,
and parser refactoring. Claude was used for explaining new concepts, helping paint the bigger picture and planning tasks by breaking up the work. They also helped review the code, test correctness and
memory handling, and organize this README.

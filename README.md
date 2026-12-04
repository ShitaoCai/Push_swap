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
| 0.5 and above | Chunk sort until radix is integrated | O(n√n) currently, O(n log n) target |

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
### nov 22
I've started working on the main function by creating an `argument_checker` function.
This function checks if the given input is actually an integer, eliminating arguments such as '--4', '+-5', '8x', an empty argument, or anything outside of the `INT_MIN` - `INT_MAX` range.
I've used the `long long` data type for this function. The reasoning behind this is because of safety of system architecture, since on Windows operating systems, the regular `long` uses 32-bits; which is the same as the `int` data type. This could still cause silent overflow. Since we use Linux on our 42 network iMacs, which uses 64-bit `long`, it should work. However, `long long` usage turns out to be good practice in terms of compatibility. 
On failure, the function returns `LLONG_MIN` value, since this can not be produced by a valid integer.
I chose to consider +5 as a valid integer. 
The functions takes the argument in string form and returns it as `long long`. I intend to re-use this function also to add them into the stack structure.

### nov 25
today I managed to finish the making of the stack with argument input. finishing the parsing making it ready for the operations. it checks for duplicate integers with some helper functions for the stack. it correctly frees up any allocated memory for any fail or error encountered.

### nov 27
fixed the edgecase on parsing and started the disorder function. using `double` and `long long` to be safe of for big stacks. 

### nov 28
fixed the disorder function and choosing to use all the numbers we calculate with as `long long`. this is because before saving a number to the correct datatype, the math happens before that, in the other `int` datatype. causing overflow when we read a stack of over 46.000 numbers. the `ARG_MAX` on the 42 schools computer is 2097152 bytes. technically that could mean around 147.000 arguments. making `long long` big enough for storing the pairs amount. the disorder function is not protected against `NULL` stacks, reasoning being for silent wrong argument passing. instead it would cause either a crash or unpredicted behaviour. 

# Resources

- [42 push_swap subject](push_swap.pdf) — operation rules, evaluation requirements,
  and performance benchmarks.
- Manual pages `man 2 write`, `man 3 malloc`, and `man 1 make` — output,
  memory allocation, and build rules.

## AI usage

ChatGPT and Codex were used to explain sorting and complexity, simulate chunk
sorting, and assist with parts of the chunk and adaptive sorters, move reporting,
and parser refactoring. They also helped review the code, test correctness and
memory handling, and organize this README.

*This project has been created as part of the 42 curriculum by alehiany and wmezgoli.*

# push_swap

## Description

push_swap is a sorting algorithm project from the 42 curriculum. The goal is to sort a stack of integers using the minimum number of operations, given two stacks (`a` and `b`) and a restricted set of stack operations. The challenge is not just to sort correctly, but to do so as efficiently as possible as the project is graded on operation count, not just correctness.

The available operations are:

| Operation | Effect |
|-----------|--------|
| `sa` | Swap top 2 elements of stack `a` |
| `sb` | Swap top 2 elements of stack `b` |
| `ss` | `sa` and `sb` simultaneously |
| `pa` | Push top of `b` onto `a` |
| `pb` | Push top of `a` onto `b` |
| `ra` | Rotate `a` upward (top goes to bottom) |
| `rb` | Rotate `b` upward |
| `rr` | `ra` and `rb` simultaneously |
| `rra` | Reverse rotate `a` (bottom goes to top) |
| `rrb` | Reverse rotate `b` |
| `rrr` | `rra` and `rrb` simultaneously |

---

## Instructions

### Compilation

```bash
make
```

This produces the `push_swap` executable.

### Execution

```bash
./push_swap [FLAGS] <numbers>
```

Numbers can be passed as separate arguments or as a single quoted string:

```bash
./push_swap 3 1 4 1 5 9
./push_swap "3 1 4 1 5 9"
```

### Flags

| Flag | Effect |
|------|--------|
| `--bench` | Print benchmark output (disorder %, strategy, total ops, per-operation breakdown) |
| `--simple` | Force the simple algorithm regardless of input |
| `--medium` | Force the medium (turk) algorithm regardless of input |
| `--complex` | Force the complex (radix) algorithm regardless of input |
| `--adaptive` | Let the dispatcher select the algorithm based on disorder (default) |

### Bonus — checker

```bash
make bonus
```

This produces the `checker` executable. It reads a list of push_swap operations from stdin and verifies whether they correctly sort the input stack. It prints `OK` if the stack is sorted and all operations are valid, or `KO` otherwise.

### Checking correctness

Pipe the output into the checker:

```bash
./push_swap $(seq -100 500 | sort -R | head -100) | ./checker $(seq -100 500 | sort -R | head -100)
```

Or count operations:

```bash
./push_swap $(seq -100 500 | sort -R | head -100) | wc -l
```

```bash
./push_swap <numbers> | ./checker <numbers>
```

Example:

```bash
./push_swap 3 1 2 | ./checker 3 1 2
OK
```

You can also type operations manually and end with `ctrl+D`:

```bash
./checker 3 1 2
ra
pb
pa
^D
OK
```

### Cleaning

```bash
make clean    # remove object files
make fclean   # remove object files and executable
make re       # fclean + compile
```

---

## Algorithms

In the case where no stratgy flag has been selected, the program uses the adaptive one as a default. The adaptive strategy measures the disorder of the input and selects among three algorithmic complexity classes accordingly.

### Disorder measurement

Before selecting a strategy, the program computes a disorder score, a value between 0 and 1 reflecting how far the input deviates from sorted order. This drives the adaptive dispatch. The dispatcher can also be overridden manually via flags.

### Shared: small input guard

All three algorithms begin with a `less_than_5` check. If `n ≤ 5`, a dedicated handler resolves the stack directly using hardcoded optimal move sequences, bypassing the main algorithm entirely. This is shared across simple, medium, and complex, no algorithm wastes its full machinery on a 3 or 4 element input. The reason this case was handled this way is both to adhere to requirements stating that the disorder should dictate the strategy used and at the same time ensure that the minimum threshold is passed. As in example, while radix sort has O(nlog(n)) complexity in terms of push-swap operations, its performance when it comes to small input numbers is not ideal.

### Simple O(n²)

A selection-sort style algorithm. It repeatedly finds the minimum remaining element in `a`, rotates it to the top, and pushes it to `b`, stopping early if `a` becomes sorted mid-pass. Once `a` is empty (or sorted), everything in `b` is pushed straight back to `a`.

**Justification:** simple to reason about and correct by construction. Chosen for low-disorder inputs where the stack is already close to sorted, in those cases the early-exit (`is_sorted` check) means it often terminates well before touching all `n` elements, making it competitive despite its O(n²) worst case.

### Medium O(n^1.5): Turk Algorithm

This is a two-phase algorithm:

**Push phase:** all elements are pushed from `a` to `b`, each inserted into their correct descending position in `b`. Before each push, the algorithm finds the cheapest node in a to move, "cheapest" meaning the combined rotation cost of bringing that node to the top of `a` and its insertion target to the top of `b`, taking into account that simultaneous rotations (rr/rrr) can be used when both stacks need to rotate in the same direction. Unlike the classic variant, no elements are kept in `a`, pushing everything to b was found empirically to produce fewer total operations.

**Pull phase:** once a is empty, elements are pulled back from `b` to `a` in order, rotating `a` to the correct insertion point before each `pa`. A final rotate_to_min aligns the minimum to the top.

**Justification:** this algorithm avoids radix's fixed-pass overhead and makes globally optimal per-element decisions using position and target information. In practice it consistently outperforms radix at n=100 and n=500 due to lower constant factors. This is the primary algorithm for the project's graded test sizes.

### Complex O(n log n): LSD Radix sort

Elements are first assigned ranks (0 to n-1) which replace their actual values for sorting purposes, this makes the bit structure uniform and predictable. The algorithm then performs one pass per bit of the rank range (`ceil(log2(n))` passes total):

Each pass routes elements with a `0` in the current bit position to `b` (leaving `1`s in `a`), then flushes `b` back to `a`. After all bit passes, `rotate_to_min` aligns the result. An early-exit check (`is_sorted`) after each flush skips any remaining passes if `a` is already fully sorted.

**Why push bit=0 specifically:** this is not a tuneable choice. Pushing `0`s to `b` and leaving `1`s in `a`, combined with the reversal that occurs during the flush, produces ascending order. Reversing the convention produces descending order. The direction is fixed by correctness, not optimization.

**Justification:** radix is included as the correct representative of the O(n log n) complexity class. Its constant factor is higher than turk's at the project's test sizes (n=100/500), which is a known and expected property of radix sort at small n — the asymptotic advantage only materialises at much larger inputs. It is nonetheless a correct, complete, and genuinely distinct algorithm from turk, serving its role in the complexity-class-aware dispatch.

---

## Team

| Login | Contributions |
|-------|--------------|
| `alehiany` | Algorithms, ranks, error handling and checker bonus |
| `wmezgoli` | Parsing, push-swap operations and Makefile  |


## Resources

### References

- [Push Swap — A journey to find most efficient sorting algorithm](https://medium.com/@ayogun/push-swap-c1f5d2d41e97)
- [Push Swap — The least amount of moves with two stacks](https://medium.com/@jamierobertdawson/push-swap-the-least-amount-of-moves-with-two-stacks-d1e76a71789a)
- [Radix Sort in push swap](https://leofu890806.medium.com/push-swap-tutorial-fa746e6aba1e)
- [Radix Sort](https://www.growingwiththeweb.com/sorting/radix-sort-lsd/): formal description of LSD radix sort and its stability properties

### AI usage

AI was used during this project for the following:

- **Algorithm design:** reasoning through the correctness of cost-based extraction inside radix (concluded it was not beneficial, the naive top-down scan is already at the n-ops-per-pass floor and cannot be improved by cherry-picking).
- **File structure:** reviewing and restructuring the project's file and function layout to improve navigability under the 5-functions-per-file constraint.
- **Code review:** reviewing `radix_algo`, `turk_algo`, and the early-exit `is_sorted` integration for correctness and edge cases.
- **Debugging:** tracing concrete examples (4-element radix sort step-by-step) to verify that the pushback phase does not require realignment operations, and that extraction order within a bit pass does not affect correctness.
- **README:** drafting and structuring this file according to the 42 requirements

AI was used as a reasoning tool and sounding board, not as a code generator. All implementation decisions were made and verified by the author.

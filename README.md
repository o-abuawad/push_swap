*This project has been created as part of the 42 curriculum by oabu-awa, yomar.*

# Push_swap

A 42 project focused on sorting data on a stack using a limited set of operations with the minimum number of moves.

---

## Description

**Push_swap** calculates and displays a minimal sequence of Push_swap operations to sort a stack of integers in ascending order.

The project uses two stacks, **a** and **b**:
- **Stack a**: starts with a list of unique integers (first argument on top).
- **Stack b**: starts empty.
- **Goal**: sort all numbers into stack **a** in ascending order (smallest on top) with stack **b** empty.

### Available Operations

| Operation | Description |
| :--- | :--- |
| `sa` / `sb` / `ss` | Swap top two elements of stack `a`, stack `b`, or both |
| `pa` / `pb` | Push the top element from one stack to another |
| `ra` / `rb` / `rr` | Rotate stack upwards (first element becomes last) |
| `rra` / `rrb` / `rrr` | Reverse rotate stack downwards (last element becomes first) |

---

## Algorithms & Complexity Analysis

All inputs are normalized to rank indices `0..n-1` (`assign_index`) where needed, and the initial **disorder** is computed before any moves as:

$$\text{disorder} = \frac{\text{inversion pairs }(i < j,\, a[i] > a[j])}{\binom{n}{2}} \in [0, 1]$$

### Implemented Strategies

1. **Simple (`--simple`, $O(n^2)$ operations, $O(n)$ space)**
   - **Algorithm:** Selection sort extraction (`selection_sort` in `simple.c`).
   - Repeatedly finds the minimum element in stack `a`, rotates it to the top via the shortest direction (`ra` or `rra`), and pushes it to stack `b` (`pb`). Once `a` is empty, pushes all elements back to `a` (`pa`).
   - **Complexity:** Up to $n/2$ rotations per extraction across $n$ elements gives $O(n^2)$ Push_swap operations and $O(n)$ memory for the linked-list stacks.

2. **Medium (`--medium`, $O(n\sqrt{n})$ operations, $O(n)$ space)**
   - **Algorithm:** Chunk / range-based partitioning (`medium_sort` in `medium.c`) with chunk window $w = \lceil\sqrt{n}\rceil$.
   - Scans stack `a` and pushes elements within the sliding index window `[0, i + w)` to stack `b`, rotating smaller elements (`index <= i`) to the bottom of `b` (`rb`) to keep `b` roughly ordered in chunks. Then extracts the maximum index from `b` via shortest rotation (`rb`/`rrb`) and pushes back to `a` (`pa`).
   - **Complexity:** Partitioning into $\sqrt{n}$ ranges limits search/rotation distance per element to $O(\sqrt{n})$, achieving $O(n\sqrt{n})$ operations (~605 ops for 100 numbers, ~5,300 ops for 500 numbers) and $O(n)$ space.

3. **Complex (`--complex`, $O(n \log n)$ partitioning strategy, $O(n)$ space)**
   - **Algorithm:** Pivot-based stack partitioning (`complex_sort` in `complex.c`, `partition_b` / `sortthree` in `sortthree.c`, `push_backa` in `pushbacka.c`).
   - Repeatedly computes the midpoint pivot between the minimum and maximum remaining indices in `a` (clamped to `maxind - 3` so the 3 largest elements stay in `a`), pushes all elements $\le \text{pivot}$ to stack `b`, and rotates elements below the sub-midpoint to the bottom of `b` (`rb`). Once 3 elements remain in `a`, `sortthree` sorts them in at most 2 moves, and `push_backa` pulls elements from `b` back to `a` in descending order.
   - **Complexity:** Halving stack `a` across $\log_2 n$ partition passes requires $O(n \log n)$ partitioning operations while keeping elements grouped by range in `b`, using $O(n)$ stack space.

4. **Adaptive (`--adaptive`, Default)**
   - Measures the initial disorder before executing any moves and selects the strategy dynamically:
     - **Small stacks ($n \le 5$):** Uses a dedicated small-stack routine (`sort_small`: extracts minimums to `b` until 3 remain, runs `sortthree`, then `pa` back), guaranteeing $\le 2$ operations for 3 numbers and $\le 10$ operations for 5 numbers.
     - **Low disorder ($\text{disorder} < 0.2$):** Uses Simple ($O(n^2)$) — low constant overhead on nearly sorted data.
     - **Medium disorder ($0.2 \le \text{disorder} < 0.5$):** Uses Medium ($O(n\sqrt{n})$) — balanced chunk sorting with very low operation counts (~5,300 ops for 500 numbers).
     - **High disorder ($\text{disorder} \ge 0.5$):** Uses Complex ($O(n \log n)$) — recursive pivot partitioning designed for heavily inverted or high-disorder inputs.

---

## Instructions

### Compilation

```bash
make        # Compile push_swap
make clean  # Remove object files
make fclean # Remove object files and binary
make re     # Recompile
```

### Usage

```bash
# Basic sorting (defaults to --adaptive)
./push_swap 2 1 3 6 5 8

# Force a specific strategy
./push_swap --simple 5 4 3 2 1
./push_swap --medium 4 67 3 87 23
./push_swap --complex 4 67 3 87 23
./push_swap --adaptive 4 67 3 87 23

# Benchmark mode (prints metrics to stderr; operations remain on stdout)
./push_swap --bench 4 67 3 87 23
./push_swap --bench --adaptive 4 67 3 87 23 2> bench.txt | ./checker_linux 4 67 3 87 23
```

---

## Team Contributions

* **oabu-awa**: Stack structure design, core stack operations (`sa`, `sb`, `pa`, `pb`, `ra`, `rra`, etc.), simple/medium/adaptive sorting, argument parsing, disorder metric, and benchmark output.
* **yomar**: Complex pivot-partitioning algorithm (`complex.c`, `sortthree.c`, `pushbacka.c`), error handling validation, and testing across input sizes and edge cases.

---

## Resources

### References
- 42 Push_swap subject specification and complexity model.
- Standard sorting algorithms and Big-O complexity references (selection sort, chunk/bucket partitioning, quicksort stack partitioning).
- Linked-list stack data structures in C.

### AI Usage
- Brainstorming edge cases (integer overflows, duplicates, mixed quoted arguments, disorder thresholds, and small-stack bounds).
- Automated testing, debugging partition boundary conditions, and reviewing documentation against 42 guidelines.

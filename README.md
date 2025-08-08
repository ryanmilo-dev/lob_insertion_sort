# lob_insertion_sort

**lob_insertion_sort** is a Python implementation of a novel, value-guided array sorting algorithm.  
The algorithm approximates the optimal insertion point for each element based on its value relative to the evolving minimum and maximum of the sorted array, then refines the position to maintain correct order. This approach blends randomness and estimation to offer an educational twist on classic insertion sort.

---

## Features

- Sorts any Python list of comparable values
- Demonstrates "guided insertion" using statistical estimation
- Designed for educational and experimental purposes

---

## Concept

Traditional insertion sort inserts each element at its correct position via a linear scan.  
**lob_insertion_sort** introduces two unique ideas:

1. **Randomized Extraction:**  
   The original array is traversed in random order (via a shuffled index list).

2. **Approximate Index Insertion:**  
   For each value to be inserted, the algorithm:
   - Tracks the current minimum and maximum in the sorted array.
   - Calculates the ratio of the new value within this min-max range.
   - Uses this ratio to estimate where (by index) the value should be inserted.
   - Refines the position by comparing with neighboring elements for true order.

This strategy is similar to *insertion sort* but attempts to “jump close” to the target position, inspired by interpolation search.

### Algorithm Steps

1. **Generate a shuffled list of indices** matching the array length.
2. **Iterate over these indices** to pull values from the original array.
3. **Estimate the insertion index** in the growing sorted array:
    - Calculate ratio:  
      `ratio = (value - min(sorted)) / (max(sorted) - min(sorted))`
    - Approximate index:  
      `int(ratio * len(sorted))`
    - Edge cases: If ratio ≤ 0, insert at front; if ≥ 1, append at end.
4. **Refine actual position** by linear search near the guessed index to preserve order.
5. **Repeat until the sorted array contains all elements.**

---

## Usage

1. Clone or download this repo.
2. Place your data in a Python list.
3. Import and use the function:

```python
from lob_insertion_sort import guided_insertion_sort

arr = [5, 2, 9, 1, 5, 6]
sorted_arr = guided_insertion_sort(arr)
print(sorted_arr)
```

---

## Optimized C Comparison

For users interested in performance benchmarking and implementation details, this repository also includes an **optimized C version**:  
**`lob_insertion_sort_opt_comparison.c`**

This file demonstrates:
- The optimized `lob_insertion_sort` algorithm in C, including min/max tracking and binary search for efficient insertion.
- A direct comparison against the C standard library’s highly optimized `qsort` function.
- Timing benchmarks and correctness verification between the two methods.

**How to use:**
1. Compile the file with:
    ```sh
    gcc -O2 lob_insertion_sort_opt_comparison.c -o lob_opt_comparison
    ```
2. Run it:
    ```sh
    ./lob_opt_comparison
    ```
3. View the output to compare execution time and correctness.

**This side-by-side benchmark highlights the strengths and limitations of educational sorting algorithms versus production-grade library routines.**

Feel free to modify the data generation or array sizes in the C file to further explore algorithmic behavior!

---

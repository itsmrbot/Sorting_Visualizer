# Sorting Visualizer

A beginner-friendly C++ console program that shows how classic sorting algorithms work, step by step, and compares their performance on the same input.

## Features

- Five algorithms: Bubble, Selection, Insertion, Merge and Quick Sort
- Takes your own integers as input (2 to 20 elements)
- Prints the array after every swap or merge
- Counts comparisons, swaps and array writes
- Shows time and space complexity
- Compare mode for 2 to 5 algorithms, with fewest and largest results and tie detection

## Requirements

A C++11 (or newer) compiler such as g++. No external libraries are needed.

## Build and Run

```bash
g++ -std=c++11 sorting_visualizer_beginner.cpp -o sorter
./sorter
```

On Windows, run `sorter.exe`. In Code::Blocks, enable *Settings → Compiler → "Have g++ follow the C++11 standard"*.

## Menu

```
===== SORTING VISUALIZER =====
1. Bubble Sort
2. Selection Sort
3. Insertion Sort
4. Merge Sort
5. Quick Sort
6. Compare Algorithms
0. Exit
```

## Example

Comparing all five algorithms on the input `4 3 2 1`:

```
Algorithm         Comparisons   Swaps   Writes  Steps
-----------------------------------------------------------
Bubble Sort       6             6       -       6
Selection Sort    6             2       -       2
Insertion Sort    6             6       -       6
Merge Sort        4             -       8       3
Quick Sort        6             2       -       2

Conclusion
Both Selection Sort and Quick Sort have the same fewest steps (2).
Both Bubble Sort and Insertion Sort have the same largest number of steps (6).
Both Selection Sort and Quick Sort have the same fewest swaps (2).
Both Bubble Sort and Insertion Sort have the same largest number of swaps (6).
Merge Sort has the fewest comparisons (4).
```

## Complexity

| Algorithm | Best | Average | Worst | Extra space |
|---|---|---|---|---|
| Bubble Sort | O(n²) | O(n²) | O(n²) | O(1) |
| Selection Sort | O(n²) | O(n²) | O(n²) | O(1) |
| Insertion Sort | O(n) | O(n²) | O(n²) | O(1) |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Quick Sort | O(n log n) | O(n log n) | O(n²) | O(log n) average, O(n) worst |

These values describe the implementations in this project. Bubble Sort has no early-exit check, so its best case is O(n²).

## Notes

- A step is one swap, except in Merge Sort, where it is one complete merge. Step counts are therefore not a direct measure of speed.
- Quick Sort uses the last element as the pivot.

## License

Released under the [MIT License](LICENSE).

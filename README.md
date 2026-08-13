# CPP-Sorting-Algorithms
C++ sorting algorithm benchmark implementing Bubble Sort, Merge Sort, and Radix Sort with runtime analysis and correctness validation across datasets of up to 50,000 elements

Your project independently runs each algorithm against the same generated data and records execution time using C++ timing utilities, making the comparison more meaningful. It also includes an is_sorted verification function to automatically confirm whether each algorithm produced correctly ordered output.

The algorithms themselves demonstrate different approaches:
- Bubble sort performs adjacent comparisons and swaps.
- Merge sort recursively divides and merges ranges.
- Radix sort distributes integers into digit-based buckets over successive passes.

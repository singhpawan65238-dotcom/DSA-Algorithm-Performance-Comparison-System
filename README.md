# DSA Algorithm Performance Comparison System

A C program that benchmarks and compares the performance of four classic sorting algorithms: **Bubble Sort**, **Selection Sort**, **Insertion Sort**, and **Quick Sort**. It measures execution time, number of comparisons, and number of swaps/shifts on an identical dataset of random integers.

## Features

* **Fair Benchmarking:** Generates a master array of random integers (0 to 99,999) and runs each sorting algorithm on an identical copy of that array.
* **Comprehensive Metrics:** Tracks three key performance indicators for every algorithm:
  * **Comparisons:** Total element-to-element comparisons performed.
  * **Swaps/Shifts:** Total element swaps (or element shifts in the case of Insertion Sort).
  * **Execution Time:** Wall-clock CPU time measured in milliseconds (`ms`).
* **Clean Reporting:** Outputs a formatted ASCII comparison table directly to the console.

## Algorithms Included

| Algorithm | Time Complexity (Average) | Time Complexity (Worst) | Space Complexity |
| :--- | :--- | :--- | :--- |
| **Bubble Sort** *(with early exit)* | O(n²) | O(n²) | O(1) |
| **Selection Sort** | O(n²) | O(n²) | O(1) |
| **Insertion Sort** | O(n²) | O(n²) | O(1) |
| **Quick Sort** *(Lomuto partition)* | O(n log n) | O(n²) | O(log n) |

## Usage

When executed, the program prompts you to enter the number of random elements (`N`) you want to sort (e.g., `5000`, `10000`, `25000`). It then runs all four algorithms sequentially and prints the comparison report.

## Example Output

```text
Enter number of elements to test (e.g., 5000, 10000, 25000): 10000

=====================================================================
 PERFORMANCE COMPARISON REPORT (Input Size N = 10000)
=====================================================================
Algorithm          | Comparisons     | Swaps/Shifts    | Time (ms)   
---------------------------------------------------------------------
Bubble Sort        | 49987432        | 24918304        | 142.3500    
Selection Sort     | 49995000        | 9991            | 48.1200     
Insertion Sort     | 24928295        | 24918304        | 31.4500     
Quick Sort         | 154320          | 76412           | 0.8900      
=====================================================================
```

## Notes on Implementation

* **Stack Overflow Warning:** The Quick Sort implementation uses the last element (`arr[high]`) as the pivot. While fast on random data, passing an already-sorted array or excessively large $N$ with degenerate pivots may cause deep recursion.
* **Memory Management:** Dynamically allocates memory for the master and working arrays using `malloc` and frees them properly before program termination.

# LBYARCH S30G    x86-to-C interface programming project
# Group 9         MENDOZA, Marco Gerard D.

## 1. Comparative Execution Time

**Note:** 2^28 was chosen due to the lack of processing power

| Vector size (n) | C kernel avg (ms) | x86-64 kernel avg (ms) | C (ns/element) | x86-64 (ns/element) | C / x86-64 | Correctness |
|      2^20       | 2.2696            | 0.7557                 | 2.16           | 0.72                | 3.00x      | Correct     |
|      2^24       | 36.3756           | 13.0492                | 2.17           | 0.78                | 2.79x      | Correct     |
|      2^28       | 729.5182          | 239.4092               | 2.72           | 0.89                | 3.05x      | Correct     |


## 2. Short Analysis

The running time jump from 2^20 -> 2^24 and 2^24 -> 2^28 is about like 16 times longer per jump.
The x86-64 kernel is usually around two to three times faster than the C kernel.
I think it's cause the debug build doesn't optimize the C code cause it keeps loading the variables from memory.
Assembly however does not need to fetch the values and instead just gets it from the register.

## 3. Program Output + Correctness Check

![Program Output + Correction Check](media/lbyarch%20test%20result.png)

## 4. Video Demonstration

[Video Demonstration](media/presentation.mp4)

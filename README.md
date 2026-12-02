# [LBYARCH] Machine Project 2 Specifications

Two files were made: `asmfile.asm` and `cfile.c`. 

The file `asmfile.asm` contains the code for implementing the actual acceleration calculation (i.e., `Acceleration = (Vf - Vi) / T`) and its necessary datatype conversions.

On the other hand, the file `cfile.c` is responsible for input collection, memory allocation, and output printing. Additionally, it also contains helper functions for automating the checks on correctness and benchmarking. It has two modes: `Manual Mode` and `Benchmark Mode`. Manual Mode allows for manual user inputting, while Benchmark Mode allows for the automated running of 30 randomized runs for each of the specific sizes (i.e., `10`, `100`, `1000`, and `10000`).

Below is a screenshot of running **Manual Mode** with the sample inputs as its input values:

![alt text](image.png)

The screenshot above shows that the results match the sample output, and that there were no mismatches in the final outputs (based on the helper function in `cfile.c`).

Further, below is a screenshot of running **Benchmark Mode**:

![alt text](image-1.png)

Each of the sizes of `Y` is ran 30 times, and averaged out in both **milliseconds (ms)** and **microseconds (us)**. Additionally, based on the correctness check, all of the randomized inputs have been successfully calculated its correct accelerations (based on the helper function in `cfile.c`).




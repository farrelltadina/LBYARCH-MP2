// Del Rosario, Ralph Andrei T.
// Tadina, Farrell B.
// S30I

// Import all the libraries needed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <windows.h>

// Calls the compute() function from asmfile.asm
extern void compute(double *matrix, int *results, int y);

// Helper function for computing the acceleration (used for checking against the results in asmfile.asm)
static int compute_c_ref(double vi, double vf, double t) {
    double accel = (((vf - vi) * 1000.0) / 3600.0) / t;
    return (int)rint(accel);
}

// Checks if any of the results from asmfile.asm's compute() function is mismatched with compute_c_ref()'s results
static int verify_results(const double *matrix, const int *results, int y) {
    int mismatches = 0;
    for (int i = 0; i < y; i++) {
        double vi = matrix[i * 3];
        double vf = matrix[i * 3 + 1];
        double t  = matrix[i * 3 + 2];
        int expected = compute_c_ref(vi, vf, t);

        // If the actual result isn't the same as the expected result, print the mismatch (5 mismatches can shown max).
        if (results[i] != expected) {
            if (mismatches < 5) {
                printf("  Mismatch at row %d: asm=%d, expected=%d\n", i, results[i], expected);
            }
            mismatches++;
        }
    }
    return mismatches;
}

// If the user types in '1' then enter manual mode.
static void run_manual_mode() {
    printf("Inputs:\n");
    int y;

    // Asks user for their inputs
    if (scanf("%d", &y) != 1 || y <= 0) {
        printf("Invalid Y value (must be positive)\n");
        return;
    }

    // Memory allocation for the matrix (y * 3 * the size of a double) and its results (y * the size of an integer)
    double *matrix = malloc(y * 3 * sizeof(double));
    int *results = malloc(y * sizeof(int));
    if (!matrix || !results) {
        printf("Memory allocation failed\n");
        free(matrix);
        free(results);
        return;
    }

    // Reads Vi, Vf, and T
    for (int i = 0; i < y; i++) {
        scanf("%lf, %lf, %lf",
              &matrix[i * 3],
              &matrix[i * 3 + 1],
              &matrix[i * 3 + 2]);
    }

    // Calls the asmfile.asm compute() function
    compute(matrix, results, y);

    // Prints the function's results
    printf("\nResults:\n");
    for (int i = 0; i < y; i++) {
        printf("%d\n", results[i]);
    }

    // Calls the verify_results() function, and prints the status and number of mismatches accordingly
    int mismatches = verify_results(matrix, results, y);
    printf("\nCorrectness Check: %s (%d mismatches)\n\n",
           mismatches == 0 ? "PASS" : "FAIL", mismatches);

    // Frees up the memory allocated for matrix and results
    free(matrix);
    free(results);
}

// If the user types in '2' then enter benchmark mode.
static void run_benchmark_mode() {

    // The sizes and number of runs mentioned in the specifications
    const int sizes[] = {10, 100, 1000, 10000};
    const int num_runs = 30;
    const int num_sizes = 4;

    // For finding the ticks per second
    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);

    // Used for seeding and randomizing numbers
    srand((unsigned int)time(NULL));

    // Prints a table header for the subsequent results
    printf("\n=== x86-64 Assembly Benchmark (Average over %d runs) ===\n", num_runs);
    printf("%-10s | %-15s | %-15s | %-18s\n",
           "Y Size", "Avg Time (ms)", "Avg Time (us)", "Correctness Check");
    printf("-----------+-----------------+-----------------+-------------------\n");

    // Loops for each of the four sizes (i.e., 10, 100, 1000, 10000)
    for (int s = 0; s < num_sizes; s++) {
        int y = sizes[s];

        // Memory allocation for matrix and results given a specific size
        double *matrix = malloc(y * 3 * sizeof(double));
        int *results = malloc(y * sizeof(int));
        if (!matrix || !results) {
            printf("%-10d | Memory allocation failed\n", y);
            free(matrix);
            free(results);
            continue;
        }

        // Initialize Y * 3 matrix with random double values (T > 0)
        for (int i = 0; i < y; i++) {
            double vi = ((double)rand() / RAND_MAX) * 100.0;        // Range: 0.0 to 100.0
            double vf = vi + ((double)rand() / RAND_MAX) * 150.0;   // Range: 0.0 to 250.0
            double t  = 1.0 + ((double)rand() / RAND_MAX) * 29.0;   // Range: 1.0 to 30.0
            matrix[i * 3]     = vi;
            matrix[i * 3 + 1] = vf;
            matrix[i * 3 + 2] = t;
        }

        // Calculates the total seconds needed for computing the acceleration of the asmfile.asm's compute()
        double total_seconds = 0.0;
        for (int r = 0; r < num_runs; r++) {
            LARGE_INTEGER start, end;
            QueryPerformanceCounter(&start);
            compute(matrix, results, y);
            QueryPerformanceCounter(&end);
            total_seconds += (double)(end.QuadPart - start.QuadPart) / (double)freq.QuadPart;
        }

        // Averages total_seconds using both milliseconds and microseconds (since some results are tiny when measured with just seconds)
        double avg_ms = (total_seconds / num_runs) * 1000.0;
        double avg_us = (total_seconds / num_runs) * 1000000.0;
        int mismatches = verify_results(matrix, results, y);

        // Prints the rest of the table (i.e., after the table header)
        printf("%-10d | %-15.6f | %-15.3f | %s (%d mismatches)\n",
               y, avg_ms, avg_us,
               mismatches == 0 ? "PASS" : "FAIL", mismatches);

        free(matrix);
        free(results);
    }
    printf("\n");
}

// Starting point of the program (can choose between Manual Mode for '1' and Benchmark Mode for '2')
int main() {
    int choice = 0;
    printf("Select Mode:\n");
    printf("1. Manual Input\n");
    printf("2. Benchmark & Correctness Check (Y = 10, 100, 1000, 10000; 30 runs each)\n");
    printf("Choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid choice.\n");
        return 1;
    }

    if (choice == 1) {
        run_manual_mode();
    } else if (choice == 2) {
        run_benchmark_mode();
    } else {
        printf("Invalid choice.\n");
        return 1;
    }

    return 0;
}
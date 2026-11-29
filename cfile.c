// Del Rosario, Ralph Andrei T.
// Tadina, Farrell B.
// S30I

#include <stdio.h>
#include <stdlib.h>

extern void compute(double *matrix, int *results, int y);

int main() {
	printf("Inputs:\n");
    int y;
    scanf("%d", &y);
    
    if(y <= 0) {
    	printf("Invalid Y value (must be positive)");
	} else {
		// Allocates memory for both matrix and results
	    double *matrix = malloc(y * 3 * sizeof(double));
	    int *results = malloc(y * sizeof(int));
	
		// Matrix turned into arr
	    for(int i = 0; i < y; i++) {
	        scanf("%lf, %lf, %lf",
	              &matrix[i * 3],
	              &matrix[i * 3 + 1],
	              &matrix[i * 3 + 2]);
	    }
	
	    compute(matrix, results, y); // asm call
	
	    printf("\nResults:\n");
	
	    for(int i = 0; i < y; i++) {
	        printf("%d\n", results[i]);
	    }
	    
	    printf("\n");
	
		// Free memory for matrix and results
	    free(matrix);
	    free(results);
	}

    return 0;
}
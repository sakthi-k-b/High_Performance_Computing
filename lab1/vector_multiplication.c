#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 10000000  // Large vector size for meaningful timing

int main(int argc, char *argv[]) {
    double *a, *b, *c;
    double startTime, endTime, execTime;
    int i;
    int num_threads;
    
    // Allocate memory for vectors
    a = (double *)malloc(N * sizeof(double));
    b = (double *)malloc(N * sizeof(double));
    c = (double *)malloc(N * sizeof(double));
    
    if (a == NULL || b == NULL || c == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    // Initialize vectors (done serially, not timed)
    for(i = 0; i < N; i++) {
        a[i] = (double)rand() / RAND_MAX * 100.0;
        b[i] = (double)rand() / RAND_MAX * 100.0;
    }
    
    // Get number of threads from command line or use default
    if (argc > 1) {
        num_threads = atoi(argv[1]);
        omp_set_num_threads(num_threads);
    } else {
        num_threads = omp_get_max_threads();
    }
    
    printf("Running Vector Multiplication with %d threads\n", num_threads);
    printf("Vector size: %d elements\n", N);
    
    // Start timing
    startTime = omp_get_wtime();
    
    // Parallel vector multiplication
    #pragma omp parallel for shared(a, b, c) private(i)
    for(i = 0; i < N; i++) {
        c[i] = a[i] * b[i];
    }
    
    // End timing
    endTime = omp_get_wtime();
    execTime = endTime - startTime;
    
    printf("Execution Time: %.6f seconds\n", execTime);
    printf("Throughput: %.2f MFLOPS\n", (N / execTime) / 1000000.0);
    
    // Verification - print first few results
    printf("\nSample Results (first 5 elements):\n");
    for(i = 0; i < 5; i++) {
        printf("c[%d] = %.2f * %.2f = %.2f\n", i, a[i], b[i], c[i]);
    }
    
    // Free memory
    free(a);
    free(b);
    free(c);
    
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 10000000  // 10 Million numbers

int main(int argc, char *argv[]) {
    double *numbers;
    double sum = 0.0;
    double startTime, endTime, execTime;
    int num_threads;
    long i;
    
    // Get number of threads from command line
    if (argc > 1) {
        num_threads = atoi(argv[1]);
        omp_set_num_threads(num_threads);
    } else {
        num_threads = omp_get_max_threads();
    }
    
    printf("========================================\n");
    printf("Sum of N Numbers - CRITICAL SECTION METHOD\n");
    printf("========================================\n");
    printf("Number of elements: %d\n", N);
    printf("Number of threads: %d\n", num_threads);
    
    // Allocate memory
    numbers = (double *)malloc(N * sizeof(double));
    if (numbers == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    // Initialize array with random values (not timed)
    printf("Initializing array...\n");
    for(i = 0; i < N; i++) {
        numbers[i] = (double)rand() / RAND_MAX * 100.0;
    }
    
    // Start timing
    startTime = omp_get_wtime();
    
    // Parallel sum using CRITICAL SECTION
    #pragma omp parallel for shared(sum, numbers)
    for(i = 0; i < N; i++) {
        #pragma omp critical
        {
            sum += numbers[i];
        }
    }
    
    // End timing
    endTime = omp_get_wtime();
    execTime = endTime - startTime;
    
    // Print results
    printf("----------------------------------------\n");
    printf("Sum: %.6f\n", sum);
    printf("Execution Time: %.6f seconds\n", execTime);
    printf("Throughput: %.2f Million ops/sec\n", (N / execTime) / 1000000.0);
    printf("========================================\n");
    
    // Free memory
    free(numbers);
    
    return 0;
}

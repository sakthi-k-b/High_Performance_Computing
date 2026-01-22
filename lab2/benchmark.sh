#!/bin/bash

echo "=========================================="
echo "OpenMP Sum Benchmark - Reduction vs Critical"
echo "=========================================="
echo ""

# Thread counts to test
THREADS=(1 2 4 6 8 10 12 16 20 32 64)

# Compile programs
echo "Compiling programs..."
gcc -fopenmp -O3 sum_reduction.c -o sum_reduction
gcc -fopenmp -O3 sum_critical.c -o sum_critical
echo "Compilation complete!"
echo ""

# Benchmark Reduction Method
echo "=========================================="
echo "REDUCTION METHOD BENCHMARK"
echo "=========================================="
echo "Threads,Time(s)" > reduction_results.csv

for t in "${THREADS[@]}"; do
    echo "Testing with $t threads..."
    result=$(./sum_reduction $t | grep "Execution Time" | awk '{print $3}')
    echo "$t,$result" >> reduction_results.csv
    echo "  Time: $result seconds"
    sleep 1
done

echo ""
echo "=========================================="
echo "CRITICAL SECTION METHOD BENCHMARK"
echo "=========================================="
echo "Threads,Time(s)" > critical_results.csv

for t in "${THREADS[@]}"; do
    echo "Testing with $t threads..."
    result=$(./sum_critical $t | grep "Execution Time" | awk '{print $3}')
    echo "$t,$result" >> critical_results.csv
    echo "  Time: $result seconds"
    sleep 1
done

echo ""
echo "=========================================="
echo "Benchmark complete!"
echo "Results saved to:"
echo "  - reduction_results.csv"
echo "  - critical_results.csv"
echo "=========================================="
echo ""

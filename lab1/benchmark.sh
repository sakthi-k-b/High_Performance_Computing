#!/bin/bash

# Benchmark script for Vector Addition and Multiplication

echo "=========================================="
echo "OpenMP Vector Operations Benchmark"
echo "=========================================="
echo ""

# Thread counts to test
THREADS=(1 2 4 6 8 10 12 16 20 24 32 64)

# Compile programs
echo "Compiling programs..."
gcc -fopenmp -O3 vector_addition.c -o vector_addition
gcc -fopenmp -O3 vector_multiplication.c -o vector_multiplication
echo "Compilation complete!"
echo ""

# Benchmark Vector Addition
echo "=========================================="
echo "VECTOR ADDITION BENCHMARK"
echo "=========================================="
echo "Threads,Time(s)" > addition_results.csv

for t in "${THREADS[@]}"; do
    echo "Testing with $t threads..."
    result=$(./vector_addition $t | grep "Execution Time" | awk '{print $3}')
    echo "$t,$result" >> addition_results.csv
    echo "  Time: $result seconds"
done

echo ""
echo "=========================================="
echo "VECTOR MULTIPLICATION BENCHMARK"
echo "=========================================="
echo "Threads,Time(s)" > multiplication_results.csv

for t in "${THREADS[@]}"; do
    echo "Testing with $t threads..."
    result=$(./vector_multiplication $t | grep "Execution Time" | awk '{print $3}')
    echo "$t,$result" >> multiplication_results.csv
    echo "  Time: $result seconds"
done

echo ""
echo "=========================================="
echo "Benchmark complete!"
echo "Results saved to:"
echo "  - addition_results.csv"
echo "  - multiplication_results.csv"
echo "=========================================="

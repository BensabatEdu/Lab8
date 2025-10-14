#!/bin/bash
echo "Testando N=100, M=10, C=4 (3 execuções):"
for i in {1..3}; do
    echo "--- Execução $i ---"
    ./prodcons_primes 100 10 4 | grep -E "(Winner|Total primes)"
done
echo ""

echo "Testando N=200, M=5, C=6 (3 execuções):"
for i in {1..3}; do
    echo "--- Execução $i ---"
    ./prodcons_primes 200 5 6 | grep -E "(Winner|Total primes)"
done

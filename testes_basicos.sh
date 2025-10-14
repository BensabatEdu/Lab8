#!/bin/bash
echo "1. Teste Pequeno (N=20, M=5, C=3):"
./prodcons_primes 20 5 3
echo ""

echo "2. Teste Médio (N=100, M=10, C=4):"
./prodcons_primes 100 10 4
echo ""

echo "3. Teste Grande (N=1000, M=20, C=8):"
./prodcons_primes 1000 20 8
echo ""

echo "4. Teste Buffer Pequeno (N=50, M=3, C=2):"
./prodcons_primes 50 3 2
echo ""

#!/bin/bash
echo "=== TESTES EXTREMOS ==="
echo ""

echo "1. MUITOS Consumidores (N=50, M=5, C=10):"
./prodcons_primes 50 5 10
echo ""

echo "2. Buffer GRANDE (N=100, M=50, C=2):"
./prodcons_primes 100 50 2
echo ""

echo "3. Apenas 1 Consumidor (N=100, M=10, C=1):"
./prodcons_primes 100 10 1
echo ""

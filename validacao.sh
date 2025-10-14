#!/bin/bash
echo "=== VALIDAÇÃO DE RESULTADOS ==="
echo ""

# Função para contar primos manualmente (validação)
count_primes_manual() {
    local n=$1
    local count=0
    for ((i=1; i<=n; i++)); do
        if [ $i -eq 1 ]; then
            continue
        fi
        prime=1
        for ((j=2; j*j<=i; j++)); do
            if [ $((i % j)) -eq 0 ]; then
                prime=0
                break
            fi
        done
        if [ $prime -eq 1 ]; then
            count=$((count + 1))
        fi
    done
    echo $count
}

echo "Verificando totais de primos conhecidos:"
echo "N=20  -> Primos esperados: $(count_primes_manual 20)"
echo "N=100 -> Primos esperados: $(count_primes_manual 100)"
echo "N=1000-> Primos esperados: 168"
echo ""

echo "Executando programa para validação:"
./prodcons_primes 20 5 3 | grep "Total primes"
./prodcons_primes 100 10 4 | grep "Total primes"
./prodcons_primes 1000 20 8 | grep "Total primes"

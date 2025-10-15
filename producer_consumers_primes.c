#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <math.h>
#include <stdint.h>
#include <time.h>
#include <string.h>

typedef long long ll;
const ll POISON = -1LL; 


ll *buffer = NULL;
int M = 0;                 
int C = 0;                 
ll N = 0;                  

int out_idx = 0;           
int in_block_size = 0;     
int count_in_buffer = 0;   

ll *local_count = NULL;

sem_t sem_items;           
sem_t sem_mutex;           
sem_t sem_buffer_empty;    


int isPrime(ll v) {
    if (v <= 1) return 0;
    if (v <= 3) return 1;
    if (v % 2 == 0) return (v == 2);
    ll r = (ll) sqrt((double) v);
    for (ll i = 3; i <= r; i += 2) {
        if (v % i == 0) return 0;
    }
    return 1;
}

void *producer_fn(void *arg) {
    (void)arg;
    ll produced_total = 0;

    while (produced_total < N) {
        sem_wait(&sem_buffer_empty);
        
        int k = (int) ((N - produced_total) < M ? (N - produced_total) : M);

        for (int i = 0; i < k; ++i) {
            buffer[i] = produced_total + 1 + i;
        }

        sem_wait(&sem_mutex);
        in_block_size = k;
        out_idx = 0;
        count_in_buffer = k;
        sem_post(&sem_mutex);
        for (int i = 0; i < k; ++i) {
            buffer[i] = produced_total + 1 + i; 
        }

        
        sem_wait(&sem_mutex);
        in_block_size = k;
        out_idx = 0;
        count_in_buffer = k;
        sem_post(&sem_mutex);

        
        for (int i = 0; i < k; ++i) sem_post(&sem_items);

        produced_total += k;
    }

    int remaining_poisons = C;
    while (remaining_poisons > 0) {
        sem_wait(&sem_buffer_empty);
        int k = remaining_poisons < M ? remaining_poisons : M;
        for (int i = 0; i < k; ++i) buffer[i] = POISON;

        sem_wait(&sem_mutex);
        in_block_size = k;
        out_idx = 0;
        count_in_buffer = k;
        sem_post(&sem_mutex);

        for (int i = 0; i < k; ++i) sem_post(&sem_items);
        remaining_poisons -= k;
    }

    return NULL;
}

void *consumer_fn(void *arg) {
    int tid = *(int*)arg;
    free(arg);

    while (1) {
        sem_wait(&sem_items);

        sem_wait(&sem_mutex);
        ll val = buffer[out_idx];
        out_idx = (out_idx + 1) % M;
        count_in_buffer--;
        int last = (count_in_buffer == 0);
        sem_post(&sem_mutex);

        if (last) {    
            sem_post(&sem_buffer_empty);
        }

        if (val == POISON) {
            break; 
        }

        if (isPrime(val)) local_count[tid]++;
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s N M C\n", argv[0]);
        fprintf(stderr, "  N = total numbers to produce\n");
        fprintf(stderr, "  M = buffer capacity\n");
        fprintf(stderr, "  C = number of consumers\n");
        return 1;
    }

    N = atoll(argv[1]);
    M = atoi(argv[2]);
    C = atoi(argv[3]);

    if (N <= 0 || M <= 0 || C <= 0) {
        fprintf(stderr, "N, M and C must be > 0\n");
        return 1;
    }
    
    buffer = (ll*) malloc(sizeof(ll) * M);
    local_count = (ll*) calloc(C, sizeof(ll));
    if (!buffer || !local_count) {
        perror("malloc");
        return 1;
    }
    
    sem_init(&sem_items, 0, 0);
    sem_init(&sem_mutex, 0, 1);
    sem_init(&sem_buffer_empty, 0, 1);
    
    pthread_t prod;
    pthread_t *cons = (pthread_t*) malloc(sizeof(pthread_t) * C);
    
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    pthread_create(&prod, NULL, producer_fn, NULL);
    for (int i = 0; i < C; ++i) {
        int *tid = malloc(sizeof(int));
        *tid = i;
        pthread_create(&cons[i], NULL, consumer_fn, tid);
    }
    
    pthread_join(prod, NULL);
    for (int i = 0; i < C; ++i) pthread_join(cons[i], NULL);

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double elapsed = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;
    
    ll total_primes = 0;
    int winner = 0;
    for (int i = 0; i < C; ++i) {
        total_primes += local_count[i];
        if (local_count[i] > local_count[winner]) winner = i;
    }
    
    printf("RESULTS\n");
    printf("N = %lld, M = %d, C = %d\n", N, M, C);
    printf("Total primes found: %lld\n", total_primes);
    printf("Winner consumer (0-based id): %d with %lld primes\n", winner, local_count[winner]);
    printf("Per-consumer counts:\n");
    for (int i = 0; i < C; ++i) {
        printf("  consumer %2d: %lld\n", i, local_count[i]);
    }
    printf("Elapsed time: %.6f seconds\n", elapsed);
    
    sem_destroy(&sem_items);
    sem_destroy(&sem_mutex);
    sem_destroy(&sem_buffer_empty);
    free(buffer);
    free(local_count);
    free(cons);

    return 0;
}

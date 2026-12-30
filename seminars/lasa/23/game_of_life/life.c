#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

int count, liveCount;

typedef struct{
    int i, j;
    int n, m, k;
    bool ** board;
    int * count;
    int * liveCount;
    pthread_mutex_t* lock;
    pthread_cond_t* cond;
} Cell;

void* CellLife(void* args) {
    Cell* cell = (Cell*)args;
}

void GameOfLife(bool** board, int n, int m, int k) {
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            pthread_t cellThread;
            Cell* currCell = malloc(sizeof(Cell));
            currCell->i = i;
            currCell->j = j;
            currCell->n = n;
            currCell->m = m;
            currCell->k = k;
            currCell->board = board;
            currCell.count = 0;
            currCell.liveCount = 0;
            pthread_mutex_init(&currCell.lock, NULL);
            pthread_cond_init(&currCell.cond, NULL);
            pthread_create(&cellThread, NULL, CellLife, currCell);
            pthread_detach(&cellThread);
        }
    }
}

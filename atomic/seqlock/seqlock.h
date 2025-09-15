#pragma once

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>

typedef int64_t int64_t;

struct SeqLock {
    int64_t isWriteLocked;
    int64_t Counter;
};

inline void SeqLock_Init(struct SeqLock* lock) {
    lock->isWriteLocked = 0;
    lock->Counter = 0;
}

inline int64_t SeqLock_ReadLock(struct SeqLock* lock) {
    sleep(0.01);
    int64_t val = 0;
    AtomicXchg(&val, lock->Counter);
    return val;
}

inline int64_t SeqLock_ReadUnlock(struct SeqLock* lock, int64_t value) {
    if(AtomicCas(&lock->isWriteLocked, 0, 0)){
        int x = AtomicCas(&value, lock->Counter, value);
        return x;
    }
    return 0;
}

inline void SeqLock_WriteLock(struct SeqLock* lock) {
    while(true){
        if(AtomicCas(&lock->isWriteLocked, 0, 1)){
            AtomicAdd(&lock->Counter, 1);
            return;
        }
    };
}

inline void SeqLock_WriteUnlock(struct SeqLock* lock) {
    AtomicAdd(&lock->Counter, 1);
    AtomicXchg(&lock->isWriteLocked, 0);
}

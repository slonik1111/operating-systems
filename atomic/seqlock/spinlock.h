#pragma once
#include "atomic.h"
#include <stdio.h>
#define bool	_Bool
typedef __int64_t int64_t;

struct SpinLock {
    int64_t isLocked;
};

inline void SpinLock_Init(struct SpinLock* lock) {
    AtomicXchg(&lock->isLocked, 0);
}

inline void SpinLock_Lock(struct SpinLock* lock) {
    while(!AtomicCas(&lock->isLocked, (int64_t) 0, (int64_t) 1)){
        //__sync_synchronize();
    };
}

inline void SpinLock_Unlock(struct SpinLock* lock) {
    AtomicXchg(&lock->isLocked, (int64_t) 0);
}

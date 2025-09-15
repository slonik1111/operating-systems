#pragma once

#include <stdio.h>
#define bool	_Bool
typedef __int64_t int64_t;

inline int64_t AtomicXchg(int64_t* atomic, int64_t value) {
    __asm__ __volatile__ (
            "lock; xchg %0, %1"
            : "+r" (value), "+m" (*atomic)
            );
    __sync_synchronize();
    return value;
}

inline int64_t AtomicCas(int64_t* atomic, int64_t expected, int64_t value) {
    bool result;
    asm volatile (
            "lock\n\t"
            "cmpxchg %%rbx, (%%rcx)\n\t"
            "sete %0\n\t"
            : "=ret" (result), "+b" (value), "+a" (expected)
            : "c" (atomic)
            );
    __sync_synchronize();
    return result;
}

struct SpinLock {
    int64_t isLocked;
};

inline void SpinLock_Init(struct SpinLock* lock) {
    AtomicXchg(&lock->isLocked, 0);
}

inline void SpinLock_Lock(struct SpinLock* lock) {
    while(AtomicCas(&lock->isLocked, (int64_t) 0, (int64_t) 1) == 0){
        //__sync_synchronize();
    };
}

inline void SpinLock_Unlock(struct SpinLock* lock) {
    AtomicXchg(&lock->isLocked, (int64_t) 0);
}

#pragma once

#include <stdio.h>
#include <stdbool.h>
typedef __int64_t int64_t;

inline void AtomicAdd(int64_t* atomic, int64_t value) {
    __asm__ __volatile__ (
            "lock; add %0, %1"
            : "+r" (value), "+m" (*atomic)
            );
}

inline void AtomicSub(int64_t* atomic, int64_t value) {
    AtomicAdd(atomic, -value);
}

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
        __sync_synchronize();
    };
}

inline void SpinLock_Unlock(struct SpinLock* lock) {
    AtomicXchg(&lock->isLocked, (int64_t) 0);
}


struct RwLock {
    int64_t ReadLocked;
    int64_t isWriteLocked;
    int64_t WritePotential;
    struct SpinLock spinLock;
};

inline void RwLock_Init(struct RwLock* lock) {
    lock->ReadLocked = 0;
    lock->isWriteLocked = 0;
    lock->WritePotential = 0;
    SpinLock_Init(&lock->spinLock);
}

inline void RwLock_ReadLock(struct RwLock* lock) {
    while(true){
        SpinLock_Lock(&(lock->spinLock));
        if(lock->isWriteLocked % 2 == 0 && lock->WritePotential == 0){
            AtomicAdd(&lock->ReadLocked,1);
            SpinLock_Unlock(&(lock->spinLock));
            break;
        }
        SpinLock_Unlock(&(lock->spinLock));
    };

}

inline void RwLock_ReadUnlock(struct RwLock* lock) {
    AtomicSub(&lock->ReadLocked, 1);
}

inline void RwLock_WriteLock(struct RwLock* lock) {
    AtomicAdd(&lock->WritePotential, 1);
    while(true){
        if(AtomicCas(&lock->isWriteLocked, 0, 1)){
            AtomicSub(&lock->WritePotential, 1);
            SpinLock_Unlock(&(lock->spinLock));
            break;
        }
        SpinLock_Unlock(&(lock->spinLock));
    };
}

inline void RwLock_WriteUnlock(struct RwLock* lock) {
    AtomicXchg(&lock->isWriteLocked, 0);
}

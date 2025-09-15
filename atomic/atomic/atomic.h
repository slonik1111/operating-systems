#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>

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
            "xchg %0, %1"
            : "+r" (value), "+m" (*atomic)
            );
    return value;
}
inline int64_t AtomicCas(int64_t* atomic, int64_t* expected, int64_t value) {
    bool result;
    asm volatile (
            "lock\n\t"
            "cmpxchg %%rbx, (%%rcx)\n\t"
            "sete %0\n\t"
            : "=ret" (result), "+b" (value), "+a" (*expected)
            : "c" (atomic)
            );
    return result;
}

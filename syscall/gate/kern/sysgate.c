#include <kern/sysgate.h>
#include <kern/syscall.h>
#define uint64_t long
#define uint32_t int

extern void _syscall_enter();
extern void _start_user();
//extern void write_msr(int msr, long value);
//extern long read_msr(int msr);

void wrmsr(uint64_t msr, uint64_t value)
{
    uint32_t low = value & 0xFFFFFFFF;
    uint32_t high = value >> 32;
    asm volatile (
            "wrmsr"
            :
            : "c"(msr), "a"(low), "d"(high)
            );
}

uint64_t rdmsr(uint32_t msr_id)
{
    uint64_t msr_value;
    asm volatile ( "rdmsr" : "=A" (msr_value) : "c" (msr_id) );
    return msr_value;
}

void sysgate() {
    wrmsr(IA32_EFER, rdmsr(IA32_EFER) | 0x1);
    wrmsr(IA32_LSTAR, (long)_syscall_enter);
    __asm__ volatile (
                "sysretq"
                :
                : "c"(_start_user)
            );
}

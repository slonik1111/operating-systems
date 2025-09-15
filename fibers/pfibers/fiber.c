#include "fiber.h"

#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>
#include <assert.h>
#include <stdint.h>
#include <signal.h>
#include <asm/ptrace.h>
#include <sys/user.h>

#define FIBER_STACK_SIZE (4 << 12)
struct sigframe {
    size_t r8, r9, r10, r11, r12, r13, r14, r15;
    size_t rdi, rsi, rbp, rbx, rdx, rax, rcx, rsp;
    size_t rip, flags;
};

typedef struct Fiber {
    ucontext_t context;
    void (*func)(void*);
    void* data;
    struct Fiber* next;
    int finished;
} Fiber;

Fiber* currentFiber = NULL;
Fiber* head = NULL;
int x = 0;

void fiber_sched(int signum);

void sigalrm_handler(int signum, siginfo_t* info, void* ucontext) {
    ucontext_t* uc = (ucontext_t*)ucontext;
    struct sigframe* sf = (struct sigframe*)(uc->uc_mcontext.gregs[15]);
    currentFiber->context.uc_mcontext.gregs[8] = sf->r8;
    currentFiber->context.uc_mcontext.gregs[9] = sf->r9;
    currentFiber->context.uc_mcontext.gregs[16] = sf->rip;
    currentFiber->context.uc_mcontext.gregs[17] = sf->flags;

    FiberYield();
}

void init_sigaction() {
    struct sigaction sa;
    sa.sa_sigaction = sigalrm_handler;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGALRM, &sa, NULL);
}

void FiberInit() {
    head = malloc(sizeof(Fiber));
    getcontext(&head->context);
    head->next = head;

    init_sigaction();
}

void FiberSpawn(void (*func)(void*), void* data) {
    Fiber* newFiber = malloc(sizeof(Fiber));
    if(!head) {
        head = newFiber;
    }
    getcontext(&newFiber->context);
    newFiber->context.uc_stack.ss_sp = malloc(16384);
    newFiber->context.uc_stack.ss_size = 16384;
    newFiber->context.uc_link = &head->context;
    makecontext(&newFiber->context, (void (*)(void))func, 1, data);
    newFiber->func = func;
    newFiber->data = data;
    newFiber->finished = 0;
    newFiber->next = head->next;
    head->next = newFiber;
}

void FiberYield() {
    if (!currentFiber) {
        currentFiber = head;
    } else {
        Fiber* nextFiber = currentFiber->next;
        while (nextFiber && nextFiber->finished) {
            nextFiber = nextFiber->next;
        }
        if (!nextFiber) {
            nextFiber = head;
        }
        swapcontext(&currentFiber->context, &nextFiber->context);
    }
}

int FiberTryJoin() {
    return 1;
    Fiber* fiber = head->next;
    while (fiber != head) {
        if (!fiber->finished) {
            return 0;
        }
        if(fiber->next) {
            fiber = fiber->next;
        }
    }
    return 1;
}

#include "fiber.h"

#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>
#include <assert.h>
#include <stdint.h>
#include <asm/ptrace.h>


typedef struct Fiber {
    ucontext_t context;
    void (*func)(void*);
    void* data;
    struct Fiber* next;
    int finished;
} Fiber;

Fiber* currentFiber = NULL;
Fiber* head = NULL;
extern int CurrentId;
extern int FiberIds[64];

void NextOperations(Fiber* newFiber);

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
    NextOperations(newFiber);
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
    Fiber* fiber = head->next;
    while (fiber != head) {
        if (!fiber->finished) {
            return 0;
        }
        fiber = fiber->next;
    }
    return 1;
}

void NextOperations(Fiber* newFiber){
    CurrentId = 11;
    for(int i = 0; i < 12; i++) {
        const int r = i % 3;
        if(r == 0 && i == 0) {
            continue;
        }
        FiberIds[i] = 2 - r;
    }
}
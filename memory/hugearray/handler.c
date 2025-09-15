#include <stdlib.h>
#include <bits/types/siginfo_t.h>
#include <sys/mman.h>
#include <stdio.h>

extern size_t PAGE_SIZE;
extern double* SQRTS;
double* PREV = NULL;

void CalculateSqrts(double* sqrt_pos, int start, int n);

void HandleSigsegv(int sig, siginfo_t* siginfo, void* ctx) {
    if(PREV!=NULL){
        munmap(PREV, PAGE_SIZE);
    }
    void* fault_addr = siginfo->si_addr;
    size_t page_num = (size_t)fault_addr / PAGE_SIZE;
    size_t sqrt_num = ((void*)(PAGE_SIZE * page_num) - (void*)SQRTS) / sizeof(double);
    void* page = mmap((void*)(PAGE_SIZE * page_num), PAGE_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    PREV = page;
    CalculateSqrts(page, sqrt_num, PAGE_SIZE/ sizeof(double));
    return;
}

#include "syscall.h"

int open(const char* pathname, int flags) {
    int fd = 0;
    __asm__ volatile (
            "mov $2, %%eax\n\t"
            "mov %1, %%rdi\n\t"
            "mov %2, %%esi\n\t"
            "syscall\n\t"
            "mov %%eax, %0"
            : "=rm" (fd)
            : "rm" (pathname), "rm" (flags)
            : "eax", "rdi", "esi"
            );
    return fd;
}

ssize_t read(int fd, void* buf, size_t count) {
    int fl = 0;
    __asm__ volatile (
            "mov $0, %%eax\n\t"
            "mov %2, %%edi\n\t"
            "mov %0, %%rsi\n\t"
            "mov %3, %%rdx\n\t"
            "syscall\n\t"
            "mov %%eax, %1"
            : "=rm" (buf), "=rm"(fl)
            : "rm" (fd),  "rm" (count)
            : "eax", "edi", "rsi", "rdx"
            );
    return fl;
}

ssize_t write(int fd, const void* buf, ssize_t count) {
    int fl = 0;
    __asm__ volatile (
            "mov $1, %%eax\n\t"
            "mov %2, %%edi\n\t"
            "mov %0, %%rsi\n\t"
            "mov %3, %%rdx\n\t"
            "syscall\n\t"
            "mov %%eax, %1"
            : "=rm" (buf), "=rm"(fl)
            : "rm" (fd),  "rm" (count)
            : "eax", "edi", "rsi", "rdx"
            );
    return fl;
}

int pipe(int pipefd[2]) {
    int fl = 0;
    __asm__ volatile (
            "mov $22, %%eax\n\t"
            "mov %1, %%rdi\n\t"
            "syscall\n\t"
            "mov %%eax, %0"
            : "=rm"(fl)
            : "rm" (pipefd)
            : "eax", "rdi"
            );
    return fl;
}

int close(int fd) {
    int fl = 0;
    __asm__ volatile (
            "mov $3, %%eax\n\t"
            "mov %1, %%edi\n\t"
            "syscall\n\t"
            "mov %%eax, %0"
            : "=rm" (fl)
            : "rm" (fd)
            : "eax", "edi"
            );
    return fl;
}

int dup(int oldfd) {
    int fl = 0;
    __asm__ volatile (
            "mov $32, %%eax\n\t"
            "mov %1, %%rdi\n\t"
            "syscall\n\t"
            "mov %%eax, %0"
            : "=rm" (fl)
            : "rm" (oldfd)
            : "eax", "rdi"
            );
    return fl;
}

void exit(int status) {
    __asm__ volatile (
            "mov $60, %%eax\n\t"
            "mov %0, %%edi\n\t"
            "syscall\n\t"
            :
            : "rm" (status)
            : "eax", "edi"
            );
}

pid_t fork() {
    int fd = 0;
    __asm__ volatile (
            "mov $60, %%eax\n\t"
            "syscall\n\t"
            "mov %%eax, %0"
            : "=rm" (fd)
            :
            : "eax"
            );
    return fd;
}

pid_t waitpid(pid_t pid, int* wstatus, int options) {
    int fl = 0;
    __asm__ volatile (
            "syscall\n\t"
            : "=rm" (wstatus), "=rm"(fl)
            : "rm" (pid), "rm" (options)
            );
    return fl;
}

int execve(const char* filename, char* const argv[], char* const envp[]) {
    int fl = 0;
    __asm__ volatile (
            "mov $59, %%eax\n\t"
            "mov %1, %%rdi\n\t"
            "mov %2, %%rsi\n\t"
            "mov %3, %%rdx\n\t"
            "syscall\n\t"
            "mov %%eax, %0"
            : "=rm" (fl)
            : "rm" (filename), "rm" (argv), "rm" (envp)
            : "eax", "rdi", "rsi", "rdx"
            );
    return fl;
}

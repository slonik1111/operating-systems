#include "backtrace.h"

#include <elf.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <linux/limits.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

char *AddrToName(void *addr) {
    static void *start;
    char path[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
    path[len] = '\0';
    int fd = open(path, O_RDONLY);
    off_t fsize;
    fsize = lseek(fd, 0, SEEK_END);
    start = mmap(NULL, fsize, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);
    Elf64_Ehdr* elfHeader = start;
    Elf64_Shdr* sectionHeader = start + elfHeader->e_shoff;
    Elf64_Shdr* strtabSection = NULL;
    Elf64_Shdr* symtabSection = NULL;
    char*       strtab = NULL;
    Elf64_Sym*  symtab = NULL;
    for (int i = 0; i < elfHeader->e_shnum; ++i) {
        if (sectionHeader[i].sh_type == 2) {
            symtabSection = &sectionHeader[i];
            break;
        }
    }
    for (int i = 0; i < elfHeader->e_shnum; ++i) {
        if (i == symtabSection->sh_link) {
            strtabSection = &sectionHeader[i];
            break;
        }
    }
    symtab = (Elf64_Sym *) ((char *) start + symtabSection->sh_offset);
    strtab = (char *) start + strtabSection->sh_offset;
    for (size_t i = 0; i < symtabSection->sh_size / sizeof(Elf64_Sym); ++i) {
        if (symtab[i].st_value <= (Elf64_Addr) addr && (Elf64_Addr) addr < symtab[i].st_value + symtab[i].st_size) {
            return strtab + symtab[i].st_name;
        }
    }
    return NULL;
}

int Backtrace(void* backtrace[], int limit) {
    for (int i = 0; i < limit; ++i) {
        asm volatile (
                "mov %1, %%rcx\n"
                "mov %%rbp, %%rax\n"
                "mov $0, %%rdx\n"
                "MOVE: cmp %%rdx, %%rcx\n"
                "je END\n"
                "mov (%%rax), %%rax\n"
                "inc %%rdx\n"
                "jmp MOVE\n"
                "END: mov 8(%%rax), %0\n" : "=r" (backtrace[i]) : "m" (i) : "rax", "rcx", "rdx");
        printf("%p ", backtrace[i]);
        char* buf = AddrToName(backtrace[i]);
        printf("%s\n", buf);
        if (buf[0] == 'm'&& buf[1] == 'a' && buf[2] == 'i' && buf[3] == 'n' && buf[4] == '\0') {
            return i + 1;
        }
    }


    return limit;
}

void PrintBt() {
    void* backtrace[256];
    int x = Backtrace(backtrace, 256);
    for (int i = 0; i < x; ++i) {
        printf("%p %s\n", backtrace[i], AddrToName(backtrace[i]));
    }
}

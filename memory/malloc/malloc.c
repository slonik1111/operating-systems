#include "malloc.h"

// Your code here


void* malloc(size_t size){
    size_t total_size = size + sizeof(size_t*);
    void* ptr = mmap(NULL, total_size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    *((size_t*)ptr) = total_size;
    ptr += sizeof(size_t*);
    return ptr;
}

void* realloc(void* ptr, size_t size){
    void* real_ptr = ptr - sizeof(size_t*);
    size_t old_size = *((size_t*)(real_ptr));

    size_t new_total_size = size + sizeof(size_t*);
    void* new_ptr = mremap(real_ptr, old_size, new_total_size, MREMAP_MAYMOVE, NULL);

    *((size_t*)new_ptr) = new_total_size;
    new_ptr += sizeof(size_t*);

    return new_ptr;
}

void free(void* ptr){
    size_t size = *((size_t*)(ptr - sizeof(size_t*)));
    munmap(ptr - sizeof(size_t*), size);
}
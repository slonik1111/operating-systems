        .global savectx
        .global jumpctx

// передаются RDI, RSI, RXC
// ret RAX

savectx:
    mov $0, %rax
    mov %rbp, 16(%rdi)
    mov (%rsp), %rbx
    mov %rbx, (%rdi)
    ret

jumpctx:
    mov $1, %rax
    mov 16(%rdi), %rbp
    mov (%rdi), %rbx
    mov %rbx, (%rsp)
    ret

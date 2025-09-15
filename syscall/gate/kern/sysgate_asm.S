// Your code here

.global _syscall_enter
_syscall_enter:
    push %rcx
    push %r11
    cmp $1, %edi
    jne continue
    mov %rsi, %rdi
    call sys_work
    mov $5, %rax
continue:
    cmp $2, %edi
    jne continue1
    call sys_retire
continue1:
    pop %r11
    pop %rcx
    sysretq


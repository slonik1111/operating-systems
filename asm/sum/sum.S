        .global sum
        .global sum_struct
        .global sum_array
        .global sum_args

// input:
//    rdi: первое int64_t число
//    rsi: второе int64_t число
//
// output:
//    rax: сумма чисел
//
sum:
    mov $0, %rax
    add %rdi, %rax
    add %rsi, %rax
    ret

// input:
//    rdi: указатель на структуру
//
// struct {
//     int64_t a;
//     int64_t b;
//     int64_t sum;
// };
//
// output:
//    в поле sum нужно записать сумму a и b
//
sum_struct:
    mov $0, %rax
    add (%rdi), %rax
    add 8(%rdi), %rax
    mov %rax, 16(%rdi)
    ret


// input:
//    rdi: указатель на массив int64_t
//    rsi: количество элементов в массиве
//
// output:
//    rax: сумма элементов массива
//
sum_array:
    mov $0, %rcx
    mov $0, %rax
    startloop1:
        cmp %rsi, %rcx
        jz done1
        add (%rdi, %rcx, 8), %rax
        inc %rcx
        jmp startloop1
    done1:
    ret


// input:
//    rdi: количество элементов на стеке (сразу после адреса возврата из функции)
//
// output:
//    rax: сумма элементов со стека
//
sum_args:
    mov $0, %rcx
    mov $0, %rax
    startloop2:
        cmp %rdi, %rcx
        jnb done2
        mov 8(%rsp, %rcx, 8), %rbx
        add %rbx, %rax
        inc %rcx
        jmp startloop2
    done2:
    ret

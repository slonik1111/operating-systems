#include <unistd.h>
#include <sys/wait.h>
#include "tokenizer.h"

void Exec(struct Tokenizer* tokenizer) {
    if(tokenizer->head == NULL) {
        return;
    }
    pid_t p = fork();
    if(p == 0){
        char** args = (char**) malloc(sizeof(char*) * (tokenizer->token_count + 1));
        struct Token* now = tokenizer->head;
        for(size_t i = 0;i < tokenizer->token_count; i++){
            args[i] = now->start;
            args[i][now->len] = '\0';
            now = now->next;
        }
        args[tokenizer->token_count] = NULL;
        int x = execvp(args[0], args);
        if(x < 0){
            printf("Command not found");
        }
        free(args);
    } else if (p > 0){
        wait(NULL);
    }
    return;
}

#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#include "tokenizer.h"

int CheckSyntax(struct Tokenizer* tokenizer){
    struct Token* current = tokenizer->head;
    int realCount = tokenizer->token_count;
    int cntIn = 0;
    int cntOut = 0;
    while(current != NULL){
        if(current->type == TT_INFILE){
            realCount -= 2;
            cntIn++;
            if(current->next == NULL || current->next->type != TT_WORD ||  cntIn > 1){
                return -1;
            }
        }
        if(current->type == TT_OUTFILE){
            realCount -= 2;
            cntOut++;
            if(current->next == NULL || current->next->type != TT_WORD || cntOut > 1) {
                return -1;
            }
        }
        current = current->next;
    }
    return realCount;
}

int OpenOutfile(char* outFile){
    if(outFile == NULL){
        return 0;
    }
    int fd = open(outFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    dup2(fd, STDOUT_FILENO);
    if(fd != -1)
        dup2(fd, STDOUT_FILENO);
    return fd;
}

int OpenInfile(char* inFile){
    if(inFile == NULL){
        return 0;
    }
    int fd = open(inFile, O_RDONLY);
    if(fd != -1)
        dup2(fd, STDIN_FILENO);
    return fd;
}

char** GetTokens(struct Tokenizer* tokenizer, int realTokens){
    char** tokens = (char**) malloc(sizeof(char*) * (realTokens + 1));
    tokens[realTokens] = NULL;
    struct Token* now = tokenizer->head;
    for(size_t i = 0; i < realTokens; i++){
        if(now->type != TT_WORD){
            now = now->next->next;
        }
        now->start[now->len] = '\0';
        tokens[i] = now->start;
        now = now->next;
    }
    return tokens;
}

/*
 d[0] = savedIn
 d[1] = savedOut
 d[2] = myIn
 d[3] = myOut
 */

int* openAll(struct Tokenizer* tokenizer){
    struct Token* now = tokenizer->head;
    int* descriptors = malloc(sizeof (int) * 4);
    descriptors[0] = dup(STDIN_FILENO);
    descriptors[1] = dup(STDOUT_FILENO);
    descriptors[2] = 0; descriptors[3] = 0;
    while(now != NULL){
        if(now->type == TT_INFILE){
            now = now->next;
            now->start[now->len] = '\0';
            descriptors[2] = OpenInfile(now->start);
        }
        if(now->type == TT_OUTFILE){
            now = now->next;
            now->start[now->len] = '\0';
            descriptors[3] = OpenOutfile(now->start);
        }
        now = now->next;
    }
    return descriptors;
}

void closeAll(int* descriptors){
    if(descriptors[2] > 0){
        dup2(descriptors[0], STDIN_FILENO);
        close(descriptors[2]);
    }
    if(descriptors[3] > 0){
        dup2(descriptors[1], STDOUT_FILENO);
        close(descriptors[3]);
    }
}

void Exec(struct Tokenizer* tokenizer) {
    if(tokenizer->head == NULL) {
        return;
    }
    int realTokens = CheckSyntax(tokenizer);
    if(realTokens == -1){
        printf("Syntax error");
        return;
    }
    int* descriptors = openAll(tokenizer);
    char** args = GetTokens(tokenizer, realTokens);
    if(descriptors[2] < 0 || descriptors[3] < 0){
        closeAll(descriptors);
        free(args);
        free(descriptors);
        printf("I/O error");
        return;
    }
    pid_t p = fork();
    if(p == 0){
        int x = execvp(args[0], args);
        if(x < 0){
            printf("Command not found");
        }
    } else if (p > 0) {
        wait(NULL);
    }
    closeAll(descriptors);
    free(args);
    free(descriptors);
    return;
}

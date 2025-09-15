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
    int cntPipeline = 0;
    int firstOut = -1;
    while(current != NULL){
        if(current->type == TT_INFILE){
            realCount -= 2;
            cntIn++;
            if(cntPipeline != 0 || current->next == NULL || current->next->type != TT_WORD ||  cntIn > 1){
                return -1;
            }
        }
        if(current->type == TT_OUTFILE){
            if(firstOut < 0){
                firstOut = cntPipeline;
            }
            realCount -= 2;
            cntOut++;
            if(current->next == NULL || current->next->type != TT_WORD || cntOut > 1) {
                return -1;
            }
        }
        if(current->type == TT_PIPE){
            if(current->next->type == TT_PIPE){
                return -1;
            }
            cntPipeline++;
        }
        current = current->next;
    }
    if(firstOut != cntPipeline && firstOut != -1){
        return -1;
    }
    return realCount;
}

char** GetTokens(struct Token* token, int realTokens){
    char** tokens = (char**) malloc(sizeof(char*) * (realTokens + 1));
    tokens[realTokens] = NULL;
    struct Token* now = token;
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

int* openAll(int fdIn, int fdOut){
    int* descriptors = malloc(sizeof (int) * 4);
    descriptors[0] = dup(STDIN_FILENO);
    descriptors[1] = dup(STDOUT_FILENO);
    descriptors[2] = fdIn; descriptors[3] = fdOut;
    if(fdIn != STDIN_FILENO){
        dup2(fdIn, STDIN_FILENO);
    }
    if(fdOut != STDOUT_FILENO){
        dup2(fdOut, STDOUT_FILENO);
    }
    return descriptors;
}

void closeAll(int* descriptors){
    if(descriptors[2] > 1){
        dup2(descriptors[0], STDIN_FILENO);
        close(descriptors[2]);
    }
    if(descriptors[3] > 1){
        dup2(descriptors[1], STDOUT_FILENO);
        close(descriptors[3]);
    }
}

int OneExec(struct Token* token, int fdIn, int fdOut, int size){
    int fd[2];
    pipe(fd);
    int realTokens = size;
    if(fdOut == -1){
        fdOut = fd[1];
    }
    int* descriptors = openAll(fdIn, fdOut);
    char** args = GetTokens(token, realTokens);
//    printf("%d\n", size);
//    for(int i=0;i<size;i++){
//        printf("%s\n", args[i]);
//    }
    if(descriptors[2] < 0 || descriptors[3] < 0){
        closeAll(descriptors);
        free(args);
        free(descriptors);
        printf("I/O error");
        return -1;
    }
    pid_t p = fork();
    if(p == 0){
        int x = execvp(args[0], args);
        if(x < 0){
            printf("Command not found");
        }
    } else {
        wait(NULL);
    }
//    printf("%d %d %d %d\n", descriptors[0], descriptors[1], descriptors[2], descriptors[3]);
    closeAll(descriptors);
    free(args);
    free(descriptors);
    return fd[0];
}

void Exec(struct Tokenizer* tokenizer) {
    if(tokenizer->head == NULL) {
        return;
    }
    int isSyntaxError = CheckSyntax(tokenizer);
    if(isSyntaxError == -1){
        printf("Syntax error");
        return;
    }
    struct Token* now = tokenizer->head;
    int fdPrev = STDIN_FILENO;
    while(now!=NULL){
        struct Token* start = now;
        int size = 0;
        int fdOut = -1;
        while(now != NULL && now->type!=TT_PIPE){
            if(now->type == TT_INFILE){
                now = now->next;
                now->start[now->len] = '\0';
                fdPrev = open(now->start, O_RDONLY);
                if(fdPrev == -1){
                    printf("I/O error");
                    if(fdOut > 0){
                        close(fdOut);
                    }
                    return;
                }
                size--;
            }
            if(now->type == TT_OUTFILE){
                now = now->next;
                now->start[now->len] = '\0';
                fdOut = open(now->start, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if(fdOut == -1){
                    printf("I/O error");
                    if(fdPrev > 0){
                        close(fdPrev);
                    }
                    return;
                }
                size--;
            }
            size++;
            now = now->next;
        }
        if(now == NULL && fdOut == -1){
            fdOut = STDOUT_FILENO;
        }
        int cpy = OneExec(start, fdPrev, fdOut, size);
        if(cpy == -1){
            return;
        }
        if(fdPrev > 0) {
            close(fdPrev);
        }
        fdPrev = cpy;
        if(now != NULL && now->type == TT_PIPE){
            now = now->next;
        }
    }
    return;
}

#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <stdio.h>
#include <wait.h>
#include <string.h>

int MAX = 0;
int buffer[2];

void acquire() {
    write(buffer[1], "a", 1);
}

void release() {
    char c;
    read(buffer[0], &c, 1);
}

void watcher(const char* PATH, const char* command) {
    if (fork() == 0) {
        execl(PATH, command, NULL);
    }
    wait(NULL);
    acquire();
}

void make(const char* PATH) {
    DIR* dir = opendir(PATH);

    struct dirent* entry;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        char nextPath[PATH_MAX];
        snprintf(nextPath,PATH_MAX,"%s/%s",PATH,entry->d_name);
        if (entry->d_type == DT_DIR) {
            if (fork() == 0) {
                make(nextPath);
            }
        } else if (entry->d_type == DT_REG) {
            release();
            watcher(nextPath, entry->d_name);
        }
    }
    sleep(1);
    closedir(dir);
}



int main(int argc, char *argv[]) {
    printf("1\n");
    MAX = atoi(argv[1]);

    pipe(buffer);

    for (int i = 0; i < MAX; ++i) {
        acquire();
    }

    make(".");

    close(buffer[0]);
    close(buffer[1]);

    return 0;
}

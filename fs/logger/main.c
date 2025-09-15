#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>

static volatile sig_atomic_t fl = 0;
const char* file;
size_t fileSize;
int fileCounter = 1;
FILE* fp;

void SighupHandler(int sign) {
    fl = 1;
}

void ChangeLogs() {
    for (int j = fileCounter; j > 0; --j) {
        char newFile[fileSize + 3];
        char oldFile[fileSize + 3];
        for (int i = 0; i < fileSize; ++i) {
            newFile[i] = file[i];
            oldFile[i] = file[i];
        }
        if (j == 1) {
            oldFile[fileSize] = '\0';
        } else {
            oldFile[fileSize] = '.';
            oldFile[fileSize + 1] = '0' + j - 1;
            oldFile[fileSize + 2] = '\0';
        }
        newFile[fileSize] = '.';
        newFile[fileSize + 1] = '0' + j;
        newFile[fileSize + 2] = '\0';
        rename(oldFile, newFile);
    }
    ++fileCounter;
    fclose(fp);
    fp = fopen(file, "w+");
    fl = 0;
}

int main(int argc, char *argv[]) {
    file = argv[1];
    fileSize = strlen(file);

    fp = fopen(file, "w+");

    struct sigaction sa;
    sa.sa_handler = SighupHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGHUP, &sa, NULL);
    char buffer[4096];


    while (!feof(stdin)) {
        if (fl == 1) {
            ChangeLogs();
        }
        fgets(buffer, sizeof(buffer), stdin);
        if (fl == 1) {
            ChangeLogs();
        }
        fputs(buffer, fp);
        fflush(fp);
    }
    fclose(fp);
}
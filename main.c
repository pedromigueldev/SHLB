#include "stdio.h"
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include "string.h"
#include <stdlib.h>
#include <limits.h>

#define FOLDER_SUFX "/.local/bin"

int main (int argc, char** argv) 
{

    if (argc < 3) {
        fprintf(stderr, "Not enough arguments\n");
        return 1;
    } else if (argc > 3) {
        fprintf(stderr, "Too much arguments, ignoring\n");
    }
    
    char* target = argv[1];
    char* name = argv[2];
    char* home = getenv("HOME");

    if (!home) {
        fprintf(stderr, "HOME not set\n");
        return 1;
    }

    char currentTarget[PATH_MAX];
    char destination[PATH_MAX];
    char localbin[PATH_MAX];
    if (realpath(target, currentTarget) == NULL) {
        perror("realpath");
        return 1;
    }
    if (snprintf(localbin, sizeof(localbin), "%s%s", home, FOLDER_SUFX) >= sizeof(localbin)) goto fail;
    if (snprintf(destination, sizeof(destination), "%s/%s", localbin, name) >= sizeof(destination)) {
        fail:
        fprintf(stderr, "Path too long\n");
        return 1;
    }

    if (mkdir(localbin, 0755) == -1) {
        if (errno == EEXIST) {/** no need to handle this */} else {
            perror("Error creating folder");
            return 1;
        }
    } else {
        printf("Folder '%s' created successfully.\n", localbin);
    }

    if (unlink(destination) == -1 && errno != ENOENT) { // if already existis update
        perror("unlink");
        return 1;
    }
    if(symlink(currentTarget, destination) == 0) {
        printf("linked {%s} to {%s} \n", currentTarget, destination);
    } else {
        perror("Symlink not created successfully...");
    }

    return 0;
}
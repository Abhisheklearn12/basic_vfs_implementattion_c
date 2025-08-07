
#include "vfs.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
    VFile* file = DefaultFS.Create("example.txt");
    if (file) {
        fputs("Hello from VFS in C!\n", file->file);
        fclose(file->file);
        free(file);
    }

    struct stat info;
    if (DefaultFS.Stat("example.txt", &info) == 0) {
        printf("File size: %ld bytes\n", info.st_size);
    }

    DefaultFS.Remove("example.txt");
    return 0;
}

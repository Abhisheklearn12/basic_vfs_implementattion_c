// Just a very basic virtual file system implementation in c, Trying to get understand vfs literally.

// vfs.c
#include "vfs.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/statvfs.h>
#include <sys/types.h>   // required for mode_t
#include <sys/stat.h>    // for mkdir/stat

/*
* mode_t is a POSIX-defined type used for 
* permission bits
*/

static VFile* create_file(const char* name) {
    FILE* f = fopen(name, "w+");
    if (!f) return NULL;
    VFile* vf = malloc(sizeof(VFile));
    vf->file = f;
    vf->fd = fileno(f);
    return vf;
}

static VFile* open_file(const char* name) {
    FILE* f = fopen(name, "r");
    if (!f) return NULL;
    VFile* vf = malloc(sizeof(VFile));
    vf->file = f;
    vf->fd = fileno(f);
    return vf;
}

static VFile* open_rw_file(const char* name) {
    FILE* f = fopen(name, "r+");
    if (!f) f = fopen(name, "w+");
    if (!f) return NULL;
    VFile* vf = malloc(sizeof(VFile));
    vf->file = f;
    vf->fd = fileno(f);
    return vf;
}

static int remove_file(const char* name) {
    return remove(name);
}

static int rename_file(const char* oldname, const char* newname) {
    return rename(oldname, newname);
}

static int mkdir_all(const char* path, mode_t mode) {
    // Simple version: just mkdir (does not handle nested dirs)
    return mkdir(path, mode);
}

static int list_dir(const char* dir, char*** entries, int* count) {
    DIR* d = opendir(dir);
    if (!d) return -1;

    struct dirent* entry;
    int capacity = 10;
    int size = 0;
    char** result = malloc(sizeof(char*) * capacity);

    while ((entry = readdir(d))) {
        if (size >= capacity) {
            capacity *= 2;
            result = realloc(result, sizeof(char*) * capacity);
        }
        result[size++] = strdup(entry->d_name);
    }
    closedir(d);
    *entries = result;
    *count = size;
    return 0;
}

static int stat_file(const char* path, struct stat* info) {
    return stat(path, info);
}

static int get_disk_usage(const char* path, DiskUsage* usage) {
    struct statvfs fs;
    if (statvfs(path, &fs) != 0) return -1;
    usage->AvailBytes = fs.f_bavail * fs.f_frsize;
    usage->TotalBytes = fs.f_blocks * fs.f_frsize;
    usage->UsedBytes  = (fs.f_blocks - fs.f_bfree) * fs.f_frsize;
    return 0;
}

VFS DefaultFS = {
    .Create = create_file,
    .Open = open_file,
    .OpenReadWrite = open_rw_file,
    .Remove = remove_file,
    .Rename = rename_file,
    .MkdirAll = mkdir_all,
    .List = list_dir,
    .Stat = stat_file,
    .GetDiskUsage = get_disk_usage,
};

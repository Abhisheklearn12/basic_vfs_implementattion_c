
// vfs.h
#ifndef VFS_H
#define VFS_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/stat.h>

#define INVALID_FD -1

typedef struct {
    uint64_t AvailBytes;
    uint64_t TotalBytes;
    uint64_t UsedBytes;
} DiskUsage;

typedef struct {
    uint32_t major;
    uint32_t minor;
} DeviceID;

typedef struct {
    FILE *file;
    int fd;
} VFile;

// Basic FS interface
typedef struct {
    VFile* (*Create)(const char* name);
    VFile* (*Open)(const char* name);
    VFile* (*OpenReadWrite)(const char* name);
    int    (*Remove)(const char* name);
    int    (*Rename)(const char* oldname, const char* newname);
    int    (*MkdirAll)(const char* path, mode_t mode);
    int    (*List)(const char* dir, char*** entries, int* count);
    int    (*Stat)(const char* path, struct stat* info);
    int    (*GetDiskUsage)(const char* path, DiskUsage* usage);
} VFS;

extern VFS DefaultFS;

#endif // VFS_H


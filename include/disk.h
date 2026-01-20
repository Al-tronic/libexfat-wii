// Functions handling disk I/O (reading, writing, changing directories etc.)
// Used to implement the C/C++ file I/O functions

#pragma once
#ifndef _EXFAT_DISKIO_
#define _EXFAT_DISKIO_
#include <sys/reent.h>
#include <sys/stat.h>
#include <sys/iosupport.h>
#include "partition.h"

struct File {
	uint64_t size;
	uint64_t position;	
	struct File* next; // Next file in a doubly linked list
	struct File* prev; // Previous file in a doubly linked list
	struct Partition* partition;
	bool read;
	bool write;
	bool modified;
};

struct Directory {
	
};
// File I/O functions

// Open a file handle for file `path` and put the file handle into `filestruct`
int exfat_Open(struct _reent* r, void* filestruct, const char* path, int flags, int mode);
// Close a file handle and flush its data held in memory to disk
int exfat_Close(struct _reent* r, void* handle);
// Write data to a file
ssize_t exfat_Write(struct _reent* r, void* handle, const char* buffer, size_t len);

ssize_t exfat_Read(struct _reent* r, void* handle, char* buffer, size_t len);

off_t exfat_Seek(struct _reent* r, void* handle, off_t pos, int dir);

int exfat_Rename(struct _reent* r, const char* oldname, const char* newname);

int exfat_Stat(struct _reent* r, const char* path, struct stat* stat);

int exfat_Fstat(struct _reent* r, void* handle, struct stat* stat);

int exfat_Statvfs(struct _reent* r, const char* path, struct statvfs* stat);

int exfat_Chdir(struct _reent* r, const char* name);

int exfat_Link(struct _reent* r, const char* curlink, const char* newlink);

int exfat_Unlink(struct _reent* r, const char* name);

int exfat_Ftruncate(struct _reent* r, void* handle, off_t len);

int exfat_Fsync(struct _reent* r, void* handle);


// Directory I/O

int exfat_Mkdir(struct _reent* r, const char* path, int mode);

DIR_ITER* exfat_Diropen(struct _reent* r, DIR_ITER* dirstate, const char* path);

int exfat_Dirclose(struct _reent* r, DIR_ITER* dirstate);

int exfat_Dirnext(struct _reent* r, DIR_ITER* dirstate, char* filename, struct stat* stat);

int exfat_DirReset(struct _reent* r, DIR_ITER* dirstate);
#endif

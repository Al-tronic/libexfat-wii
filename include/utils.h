#pragma once
#ifndef __EXFAT_UTILS__
#define __EXFAT_UTILS__
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "partition.h"
#include "disk.h"

#define GCC_PACKED __attribute__((packed))
#define NAME_MAX 255

inline void* alloc(uint32_t size)
{
	return malloc(size);
}

inline void free_(void* ptr)
{
	if (!ptr)
		return;
	free(ptr);
}

inline struct Partition* exfat_GetPartitionFromPath(const char* path)
{
	const devoptab_t* tab = GetDeviceOpTab(path);
	if (!tab) return nullptr;
	return (struct Partition*)tab->deviceData;
}

inline bool exfat_GetEntryFromPath(const char* path, struct Partition* partition, struct Directory* outdirent)
{
	const char* pos = path;
	uint32_t curcluster = 0;
	if (*pos == '/')
	{
		curcluster = partition->rootdir;
	}
	else
		curcluster = partition->cwdcluster;
	
	bool found = false;
	while (!found)
	{
		const char* next = strchr(pos, '/');
		
	}
}
#endif

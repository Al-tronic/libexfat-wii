#pragma once
#ifndef __EXFAT_UTILS__
#define __EXFAT_UTILS__
#include <stdio.h>
#include <stdlib.h>

#include "partition.h"

#define GCC_PACKED __attribute__((packed))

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
#endif

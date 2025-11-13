#include <stdio.h>
#include <stdlib.h>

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

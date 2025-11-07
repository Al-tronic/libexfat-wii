#include <stdio.h>
#include <stdlib.h>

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

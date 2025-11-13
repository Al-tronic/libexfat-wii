#include "disk.h"

int exfat_Open(struct _reent* r, void* filestruct, const char* path, int flags, int mode)
{
	struct File* file = (struct File*)filestruct;
	const char* pathend = nullptr;
	
}

int exfat_Close(struct _reent* r, void* handle)
{
}

ssize_t exfat_Write(struct _reent* r,  void* handle, const char* buffer, size_t len)
{
} 

#include "disk.h"
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#include "partition.h"
#include "utils.h"

int exfat_Open(struct _reent* r, void* filestruct, const char* path, int flags, int mode)
{
	struct File* file = (struct File*)filestruct;
	const char* pathend = nullptr;
	struct Partition* partition = exfat_GetPartitionFromPath(path);
	if (!partition)
	{
		r->_errno = ENODEV;
		return -1;
	}

	if (strchr(path, ':') != nullptr)
		path = strchr(path, ':') + 1;
	if (strchr(path, ':') != nullptr)
	{
		r->_errno = ENODEV;
		return -1;
	}
	
	if ((flags & 0x03) == O_RDONLY)
	{
		file->read = true;
		file->write = false;
	}
	else if ((flags & 0x03) == O_WRONLY)
	{
		file->read = false;
		file->write = true;
	}
	else if ((flags & 0x03) == O_RDWR)
	{
		file->read = true;
		file->write = true;
	}
	else
	{
		r->_errno = EACCES;
		return -1;
	}
	if (file->write && partition->readonly)
	{
		r->_errno = EROFS;
		return -1;
	}

	file->modified = false;
	file->position = 0;
	file->prev = nullptr;
	file->next = nullptr;
	LWP_MutexLock(partition->lock);
	
	LWP_MutexUnlock(partition->lock);
	if (!partition->firstopen)
		partition->firstopen = file;
}

int exfat_Close(struct _reent* r, void* handle)
{
}

ssize_t exfat_Write(struct _reent* r,  void* handle, const char* buffer, size_t len)
{
} 

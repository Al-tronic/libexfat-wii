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
	struct Directory dir = {};
	bool exists = exfat_GetEntryFromPath(path, partition, &dir);
	if ((flags & O_CREAT) && (flags & O_EXCL) && exists)
	{
		LWP_MutexUnlock(partition->lock);
		r->_errno = EEXIST;
		return -1;
	}
	LWP_MutexUnlock(partition->lock);
	if (!partition->firstopen)
	{
		partition->firstopen = file;
		partition->lastopen = file;
	}
	else
	{
		file->prev = partition->lastopen;
		partition->lastopen = file;
	}
	partition->openfiles++;
	return (int)file;
}

int exfat_Close(struct _reent* r, void* handle)
{
	if (!handle)
	{
		r->_errno = EBADF;
		return -1;
	}
	struct File* file = (struct File*)handle;
	struct File* prev = file->prev;
	prev->next = file->next;
	prev->next->prev = file->prev;
	file->partition->openfiles--;
	return 0;
}

ssize_t exfat_Write(struct _reent* r,  void* handle, const char* buffer, size_t len)
{
}

ssize_t exfat_Read(struct _reent* r, void* handle, char* buffer size_t len)
{
	struct File* file = (struct File*)handle;
	struct Partition* partition = file->partition;
	if (len <= 0)
		return 0;
	if (!handle || !file->read)
	{
		r->_errno = EBADF;
		return -1;
	}

	size_t sectors = len / partition->sectorsize;
	size_t remainder = len % partition->sectorsize;
	partition->disk->readSectors(

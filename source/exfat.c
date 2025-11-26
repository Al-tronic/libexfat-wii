#include <sys/iosupport.h>
#include <ogc/disc_io.h>
#include <string.h>
#include <memory.h>

#include "exfat.h"
#include "partition.h"
#include "disk.h"
#include "utils.h"

static const devoptab_t exfat_defaultdevoptab = {
	"exfat",
	sizeof(struct File),
	exfat_Open,
	exfat_Close,
	exfat_Write,
	exfat_Read,
	exfat_Seek,
	exfat_Fstat,
	exfat_Stat,
	exfat_Link,
	exfat_Unlink,
	exfat_Chdir,
	exfat_Rename,
	exfat_Mkdir,
	sizeof(struct Directory),
	exfat_Diropen,
	exfat_DirReset,
	exfat_Dirnext,
	exfat_Dirclose,
	exfat_Statvfs,
	exfat_Ftruncate,
	exfat_Fsync,
	nullptr,
	nullptr,
	nullptr
};

bool exfatInit(void)
{
	return true;
}

bool exfatMount(const char* name, const DISC_INTERFACE* disk)
{
	if (!name || strlen(name) > 8 || !disk)
		return false;
	if (!disk->startup() || !disk->isInserted())
		return false;

	uint8_t sector[4096] = {};
	if (disk->readSectors(0, 1, sector) == 0)
		return false;
	
	char devname[10] = {};
	strcpy(devname, name);
	strcat(devname, ":");
	if (FindDevice(devname) >= 0)
		return true;
	
	devoptab_t* tab = alloc(sizeof(devoptab_t) + sizeof(struct Partition) + 
		strlen(devname) + 1);
	if (!tab)
		return false;
	memcpy(tab, &exfat_defaultdevoptab, sizeof(devoptab_t));
	struct Partition* partition = (struct Partition*)(tab + sizeof(devoptab_t));
	strncpy(partition->name, devname, 10);
	tab->deviceData = partition;
	partition->disk = disk;
	char* namecopy = (char*)(tab + sizeof(devoptab_t) + sizeof(struct Partition));
	strcpy(namecopy, name);
	tab->name = namecopy;
	if (!exfat_CreatePartition(partition, sector))
	{
		free_(tab);
		return false;
	}

	AddDevice(tab);
	return true;
}

void exfatUnmount(const char* name)
{
	if (FindDevice(name) < 0)
		return;
	const devoptab_t* tab = GetDeviceOpTab(name);
	if (tab->open_r != exfat_Open)
		return; // Not a device we mounted
	struct Partition* partition = tab->deviceData;
	// TODO: Add closing/flushing files
	RemoveDevice(name);
	free_((void*)tab);
}

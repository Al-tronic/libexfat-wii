#include <sys/iosupport.h>
#include <ogc/disc_io.h>
#include <string.h>

#include "exfat.h"
#include "utils.h"

static const devoptab_t exfat_defaultdevoptab = {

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
	
	char devname[10] = {};
	strcpy(devname, name);
	strcat(devname, ":");
	if (FindDevice(devname) >= 0)
		return true;
	
	devoptab_t* tab = alloc(sizeof(devoptab_t) + strlen(devname) + 1);
	if (!tab)
		return false;
	char* finalname = (char*)(sizeof(devoptab_t) + 1);
	memcpy(tab, &exfat_defaultdevoptab, sizeof(devoptab_t));
	strcpy(devname, finalname);
	tab->name = finalname;

	AddDevice(tab);
	return true;
}

void exfatUnmount(const char* name)
{

}

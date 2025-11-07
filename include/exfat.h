#pragma once
#ifndef _LIBEXFAT_H_
#define _LIBEXFAT_H_

#include <sys/iosupport.h>

bool exfatInit(void);

bool exfatMount(const char* name, const DISC_INTERFACE* disk);

void exfatUnmount(const char* name);

#endif // _LIBEXFAT_H_

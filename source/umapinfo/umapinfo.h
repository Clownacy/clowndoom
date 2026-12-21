#ifndef UMAPINFO_H
#define UMAPINFO_H

#include <stddef.h>

#include "../clownlibs/clowncommon/clowncommon.h"
#include "syntactic.h"

cc_bool UMapInfo_Apply(UMapInfo *umapinfo, const char *data, size_t data_size);
#define UMapInfo_Destroy DestroyUMapInfo

#endif /* UMAPINFO_H */

#ifndef __M_UMAPINFO__
#define __M_UMAPINFO__

#include "umapinfo/umapinfo.h"

extern UMapInfo umapinfo;

void UMapInfo_LoadDefault(void);
void UMapInfo_LoadFromCurrentWAD(void);

const MapInfo* UMapInfo_GetCurrentMap(void);

#endif /* __M_UMAPINFO__ */

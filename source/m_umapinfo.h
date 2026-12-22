#ifndef __M_UMAPINFO__
#define __M_UMAPINFO__

#include "umapinfo/umapinfo.h"

extern UMapInfo umapinfo;
extern MapInfo *current_umapinfo;

void UMapInfo_LoadDefault(void);
void UMapInfo_LoadFromCurrentWAD(void);

void UMapInfo_UpdateCurrentMap(void);

#endif /* __M_UMAPINFO__ */

#ifndef DOLPHIN_CARD_H
#define DOLPHIN_CARD_H

#include "toshi/Defines.h"

// The part of Nintendo's memory card library the game uses (main.dol's own
// code). The ...Async calls return at once; CARDGetResultCode tells when one
// is done.
struct CARDFileInfo;
struct CARDStat;

extern "C" {
void CARDInit();
TINT CARDGetResultCode(TINT a_iChannel);
TINT CARDProbeEx(TINT a_iChannel, TINT *a_piMemSize, TINT *a_piSectorSize);
TINT CARDMountAsync(TINT a_iChannel, void *a_pWorkArea, void (*a_fnDetach)(), void (*a_fnAttach)(TINT, TINT));
TINT CARDUnmount(TINT a_iChannel);
TINT CARDCheckAsync(TINT a_iChannel, void *a_pCallback);
TINT CARDFormatAsync(TINT a_iChannel, void *a_pCallback);
TINT CARDFreeBlocks(TINT a_iChannel, TINT *a_piBytesFree, TINT *a_piFilesFree);
TINT CARDCreateAsync(TINT a_iChannel, const TCHAR *a_szFileName, TUINT a_uiSize, CARDFileInfo *a_pFile,
                     void *a_pCallback);
TINT CARDOpen(TINT a_iChannel, const TCHAR *a_szFileName, CARDFileInfo *a_pFile);
TINT CARDFastOpen(TINT a_iChannel, TINT a_iFileNo, CARDFileInfo *a_pFile);
TINT CARDClose(CARDFileInfo *a_pFile);
TINT CARDReadAsync(CARDFileInfo *a_pFile, void *a_pBuffer, TINT a_iLength, TINT a_iOffset, void *a_pCallback);
TINT CARDWriteAsync(CARDFileInfo *a_pFile, void *a_pBuffer, TINT a_iLength, TINT a_iOffset, void *a_pCallback);
TINT CARDFastDeleteAsync(TINT a_iChannel, TINT a_iFileNo, void *a_pCallback);
TINT CARDGetStatus(TINT a_iChannel, TINT a_iFileNo, CARDStat *a_pStat);
TINT CARDSetStatusAsync(TINT a_iChannel, TINT a_iFileNo, CARDStat *a_pStat, void *a_pCallback);
}

#endif

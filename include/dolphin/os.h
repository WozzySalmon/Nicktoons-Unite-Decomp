#ifndef DOLPHIN_OS_H
#define DOLPHIN_OS_H

#include "toshi/Defines.h"

// The part of Nintendo's OS library the game uses (main.dol's own code).
struct OSAlarm;
struct OSThread;
class TMutex;
class TSemaphore;

extern "C" {
void OSReport(const TCHAR *a_szFormat, ...);
TUINT32 OSGetTick();
TBOOL OSGetResetButtonState();
void OSResetSystem(TINT a_iReset, TINT a_iResetCode, TINT a_iForceMenu);
TINT OSGetSoundMode();
void OSSetSoundMode(TINT a_iMode);

// Memory.
TUINT OSGetArenaHi();
TUINT OSGetArenaLo();
void OSSetArenaLo(TUINT a_uiArenaLo);
TUINT OSInitAlloc(TUINT a_uiArenaStart, TUINT a_uiArenaEnd, TINT a_iMaxHeaps);
TINT OSCreateHeap(TUINT a_uiStart, TUINT a_uiEnd);
TINT OSSetCurrentHeap(TINT a_iHeap);
void *OSAllocFromHeap(TINT a_iHeap, TUINT a_uiSize);
void OSFreeToHeap(TINT a_iHeap, void *a_pMem);
TINT OSCheckHeap(TINT a_iHeap);

// Threads. Toshi's TSemaphore and TMutex hold the OS's own objects.
void OSInitSemaphore(TSemaphore *a_pSemaphore, TINT a_iCount);
TINT OSSignalSemaphore(TSemaphore *a_pSemaphore);
TINT OSWaitSemaphore(TSemaphore *a_pSemaphore);
TINT OSTryWaitSemaphore(TSemaphore *a_pSemaphore);
void OSInitMutex(TMutex *a_pMutex);
void OSLockMutex(TMutex *a_pMutex);
TBOOL OSTryLockMutex(TMutex *a_pMutex);
void OSUnlockMutex(TMutex *a_pMutex);
TBOOL OSCreateThread(OSThread *a_pThread, void *(*a_pFunc)(void *), void *a_pParam, void *a_pStack,
                     TUINT a_uiStackSize, TINT a_iPriority, TUINT16 a_uiAttr);
TINT OSResumeThread(OSThread *a_pThread);
TINT OSSuspendThread(OSThread *a_pThread);
void OSCancelThread(OSThread *a_pThread);
OSThread *OSGetCurrentThread();

void OSCreateAlarm(OSAlarm *a_pAlarm);
void OSSetAlarm(OSAlarm *a_pAlarm, long long a_iTicks, void (*a_pHandler)(OSAlarm *, void *));
}

#endif

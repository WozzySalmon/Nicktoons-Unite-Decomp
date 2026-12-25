#ifndef DOLPHIN_DVD_H
#define DOLPHIN_DVD_H

// The part of Nintendo's DVD library (dolphin/dvd.h) the game code uses. The
// library itself stays the original's code in main.dol.

#include "dolphin/types.h"

typedef struct DVDFileInfo DVDFileInfo;
typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCallback)(s32 result, DVDFileInfo *fileInfo);

// The states of the drive and of a command.
#define DVD_STATE_FATAL_ERROR -1
#define DVD_STATE_END 0
#define DVD_STATE_BUSY 1
#define DVD_STATE_WAITING 2
#define DVD_STATE_COVER_CLOSED 3
#define DVD_STATE_NO_DISK 4
#define DVD_STATE_COVER_OPEN 5
#define DVD_STATE_WRONG_DISK 6
#define DVD_STATE_MOTOR_STOPPED 7
#define DVD_STATE_PAUSING 8
#define DVD_STATE_IGNORED 9
#define DVD_STATE_CANCELED 10
#define DVD_STATE_RETRY 11

// The SDK's command block (0x30 bytes).
struct DVDCommandBlock {
    DVDCommandBlock *next;
    DVDCommandBlock *prev;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void *addr;
    u32 currTransferSize;
    u32 transferredSize;
    void *id;
    void *userData;
    void *callback;
};

// An open file on the disc (0x3C bytes).
struct DVDFileInfo {
    DVDCommandBlock cb;   // 0x0
    u32 startAddr;        // 0x30
    u32 length;           // 0x34
    DVDCallback callback; // 0x38
};

int DVDOpen(const char *fileName, DVDFileInfo *fileInfo) __asm__("DVDOpen");
int DVDClose(DVDFileInfo *fileInfo) __asm__("DVDClose");
int DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, DVDCallback callback, s32 prio)
    __asm__("DVDReadAsyncPrio");
s32 DVDGetCommandBlockStatus(const DVDCommandBlock *block) __asm__("DVDGetCommandBlockStatus");

#ifdef __cplusplus
extern "C" {
#endif
s32 DVDGetDriveStatus(void);
BOOL DVDCheckDisk(void);
#ifdef __cplusplus
}
#endif

#endif

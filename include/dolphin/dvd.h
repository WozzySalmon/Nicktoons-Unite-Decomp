#ifndef DOLPHIN_DVD_H
#define DOLPHIN_DVD_H

// The part of Nintendo's DVD library (dolphin/dvd.h) the game code uses. The
// library itself stays the original's code in main.dol; its functions aren't
// named in symbols.txt yet, so they are declared with their addresses.

typedef unsigned long u32;
typedef long s32;

struct DVDFileInfo;
typedef void (*DVDCallback)(s32 result, DVDFileInfo *fileInfo);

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

#endif

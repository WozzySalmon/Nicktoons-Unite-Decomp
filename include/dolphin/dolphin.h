#ifndef DOLPHIN_DOLPHIN_H
#define DOLPHIN_DOLPHIN_H

// The part of Nintendo's library that the game's C files use (startup and
// TGFX), with the names of its own headers. The library stays the original's
// code in main.dol.

#include "dolphin/types.h"

#define TRUE 1
#define FALSE 0
#ifndef NULL
#define NULL 0
#endif

void *memset(void *pDest, int iValue, unsigned int uiSize);
void *memcpy(void *pDest, const void *pSrc, unsigned int uiSize);

// OS
#define OSRoundUp32B(x) (((u32)(x) + 32 - 1) & ~(32 - 1))
#define OSRoundDown32B(x) (((u32)(x)) & ~(32 - 1))
extern u32 __OSBusClock[]; // at 0x800000F8 (an array, because ProDG reaches small variables through r13)
#define OS_TIMER_CLOCK (__OSBusClock[0] / 4)
#define OSMillisecondsToTicks(ms) ((ms) * (OS_TIMER_CLOCK / 1000))

#define OS_FONT_ENCODE_SJIS 1
#define OS_FONT_ROM_SIZE_ANSI 0x3000
#define OS_FONT_ROM_SIZE_SJIS 0x4D000
#define OS_FONT_SIZE_ANSI 0x10120
#define OS_FONT_SIZE_SJIS 0x90EE4

#define OS_LANG_ENGLISH 0
#define OS_LANG_GERMAN 1
#define OS_LANG_FRENCH 2
#define OS_LANG_SPANISH 3
#define OS_LANG_ITALIAN 4
#define OS_LANG_DUTCH 5

#define OS_RESET_RESTART 0

typedef struct OSThread OSThread;
typedef struct OSContext OSContext;
typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm *alarm, OSContext *context);
struct OSAlarm {
    OSAlarmHandler handler;
    u32 tag;
    s64 fire;
    OSAlarm *prev;
    OSAlarm *next;
    s64 period;
    s64 start;
};

// The console's built-in font.
typedef struct OSFontHeader {
    u16 fontType;
    u16 firstChar;
    u16 lastChar;
    u16 invalChar;
    u16 ascent;
    u16 descent;
    u16 width;
    u16 leading;
    u16 cellWidth;
    u16 cellHeight;
    u32 sheetSize;
    u16 sheetFormat;
    u16 sheetColumn;
    u16 sheetRow;
    u16 sheetWidth;
    u16 sheetHeight;
    u16 widthTable;
    u32 sheetImage;
    u32 sheetFullSize;
    u8 c0;
    u8 c1;
    u8 c2;
    u8 c3;
} OSFontHeader;

void OSReport(const char *szFormat, ...);
void OSPanic(const char *szFile, int iLine, const char *szFormat, ...);
void *OSGetArenaLo(void);
void OSSetArenaLo(void *pArenaLo);
void OSCreateAlarm(OSAlarm *pAlarm);
void OSSetAlarm(OSAlarm *pAlarm, s64 iTicks, OSAlarmHandler pHandler);
OSThread *OSGetCurrentThread(void);
s32 OSSuspendThread(OSThread *pThread);
s32 OSResumeThread(OSThread *pThread);
BOOL OSGetResetButtonState(void);
void OSResetSystem(int iReset, u32 uiResetCode, BOOL bForceMenu);
u8 OSGetLanguage(void);
u16 OSGetFontEncode(void);
BOOL OSInitFont(OSFontHeader *pFont, void *pTemp);
char *OSGetFontTexture(const char *szText, void *pImage, s32 iPos, s32 iStride, u32 *pWidth);
void DCFlushRange(void *pData, u32 uiSize);
void DCStoreRange(void *pData, u32 uiSize);

// The audio memory, and the VM library that uses it as the game's code's
// backing store.
#define VM_PRP_LRU 0
#define VM_PRP_RANDOM 1
#define VM_PRP_FIFO 2
u32 ARInit(u32 *pStackIndex, u32 uiNumEntries);
u32 ARAlloc(u32 uiSize);
void ARQInit(void);
void AIInit(u8 *pStack);
void AXInit(void);
void VMInit(u32 uiMainMemorySize, u32 uiARAMBase, u32 uiARAMSize);
BOOL VMAlloc(u32 uiVirtualAddress, u32 uiSize);
void VMStoreAllPages(void);
void VMSetPageReplacementPolicy(int ePolicy);

// The disc
#include "dolphin/dvd.h"
void DVDInit(void);
#define DVDReadAsync(fileInfo, addr, length, offset, callback) DVDReadAsyncPrio((fileInfo), (addr), (length), (offset), (callback), 2)
#define DVDGetFileInfoStatus(fileInfo) DVDGetCommandBlockStatus(&(fileInfo)->cb)

#endif

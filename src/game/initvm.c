/* Unit 0x800414E0-0x80041990 (main.dol): starts the console and brings the game's
 * code in. The original's name is in its OSPanic calls.
 *
 * Most of the game's code is in files/vmtext.bin. It runs at 0x7F004000, where there is
 * no memory: Nintendo's VM library keeps it in the audio memory and copies pages of
 * it to main memory when they are needed. */

#include "toshi/TGFX_GC.h"
#include "game/initvm.h"

#define INITVM_FILE "Z:/Projects/NickToons/Source/Startup/initvm.c"

#define VM_MAIN_MEMORY_SIZE 0x180000
#define VM_SIZE 0x600000
#define VM_CODE_SIZE 0x400000 /* the rest of VM_SIZE is free */

/* Where the linker puts the game's code, and its end. */
extern u8 _vmtext_start[] __asm__("__12AApplication");
extern u8 _vmtext_end[];
asm(".set _vmtext_end, 0x7F315AA0");

/* The part of the virtual memory after the code: the "POOL_VirtualMemory" of
 * game/AMemoryPools.cpp. */
u8 *g_pVirtualMemory;
u32 g_uiVirtualMemorySize;

static void *s_pOldArenaLo;

static u32 s_auiARAMStack[8];

static struct {
    OSAlarm m_oAlarm;
    OSThread *m_pThread;
} s_oSleep;

static void InitHardware(void);
static void LoadCode(void *pDest, int iSize);
static void *AllocateTemp(int iSize);
static void FreeTemp(void);
static void ResetConsole(void);
static void ShowDiscError(int iStatus);

void InitVM(void)
{
    int iSize = _vmtext_end - _vmtext_start;

    if (iSize > VM_CODE_SIZE)
        OSPanic(INITVM_FILE, 56, "PANIC: VM section is larger than backing store size!!!\n");

    InitHardware();
    VMInit(VM_MAIN_MEMORY_SIZE, ARAlloc(VM_SIZE), VM_SIZE);
    TGFXInit();
    InitDiscErrorFont();
    VMAlloc((u32)_vmtext_start, VM_SIZE);
    g_pVirtualMemory = _vmtext_start + VM_CODE_SIZE;
    g_uiVirtualMemorySize = VM_SIZE - VM_CODE_SIZE;

    LoadCode(_vmtext_start, iSize);
    VMStoreAllPages();
    VMSetPageReplacementPolicy(VM_PRP_RANDOM);
}

static void InitHardware(void)
{
    ARInit(s_auiARAMStack, 8);
    ARQInit();
    AIInit(NULL);
    AXInit();
    DVDInit();
    VIInit();
}

static void LoadCode(void *pDest, int iSize)
{
    DVDFileInfo oFile;
    int iReadSize = OSRoundUp32B(iSize);
    void *pBuffer = AllocateTemp(iReadSize);
    int iStatus;

    if (!DVDOpen("/vmtext.bin", &oFile))
        OSPanic(INITVM_FILE, 117, "PANIC: Unable to open vmtext bin file!!!\n");

    VMSetPageReplacementPolicy(VM_PRP_FIFO);
    DVDReadAsync(&oFile, pBuffer, iReadSize, 0, NULL);

    while ((iStatus = DVDGetFileInfoStatus(&oFile)) != DVD_STATE_END) {
        if (OSGetResetButtonState())
            ResetConsole();

        switch (iStatus) {
        case DVD_STATE_FATAL_ERROR:
        case DVD_STATE_NO_DISK:
        case DVD_STATE_COVER_OPEN:
        case DVD_STATE_WRONG_DISK:
        case DVD_STATE_RETRY:
            ShowDiscError(iStatus);
            break;
        }
        SleepMilliseconds(5);
    }

    memcpy(pDest, pBuffer, iSize);
    DVDClose(&oFile);
    FreeTemp();
}

static void *AllocateTemp(int iSize)
{
    u8 *pMem;

    s_pOldArenaLo = OSGetArenaLo();
    pMem = (u8 *)OSRoundUp32B(s_pOldArenaLo);
    OSSetArenaLo(pMem + iSize);
    return pMem;
}

static void FreeTemp(void)
{
    OSSetArenaLo(s_pOldArenaLo);
}

/* Once the button is up again. */
static void ResetConsole(void)
{
    while (OSGetResetButtonState())
        SleepMilliseconds(5);

    VISetBlack(TRUE);
    VIFlush();
    VIWaitForRetrace();
    OSResetSystem(OS_RESET_RESTART, 0, FALSE);
}

static void WakeUp(OSAlarm *pAlarm, OSContext *pContext);

void SleepMilliseconds(int iMilliseconds)
{
    OSCreateAlarm(&s_oSleep.m_oAlarm);
    s_oSleep.m_pThread = OSGetCurrentThread();
    OSSetAlarm(&s_oSleep.m_oAlarm, OSMillisecondsToTicks(iMilliseconds), WakeUp);
    OSSuspendThread(s_oSleep.m_pThread);
}

static void WakeUp(OSAlarm *pAlarm, OSContext *pContext)
{
    OSResumeThread(s_oSleep.m_pThread);
}

/* The game's own disc error screen (ADiscErrorScreen) isn't in memory yet. */
static void ShowDiscError(int iStatus)
{
    const char *szMessage = NULL;
    int eLanguage = OSGetLanguage();
    int iLanguage;

    /* Only English on this disc. */
    switch (eLanguage) {
    case OS_LANG_ENGLISH:
        iLanguage = 0;
        break;
    case OS_LANG_GERMAN:
        iLanguage = 0;
        break;
    case OS_LANG_FRENCH:
        iLanguage = 0;
        break;
    case OS_LANG_SPANISH:
        iLanguage = 0;
        break;
    case OS_LANG_ITALIAN:
        iLanguage = 0;
        break;
    default:
        iLanguage = 0;
        break;
    }

    TGFXBeginText();
    InitDiscErrorText();

    do {
        if (iStatus != DVD_STATE_FATAL_ERROR && OSGetResetButtonState())
            ResetConsole();

        switch (iStatus) {
        case DVD_STATE_FATAL_ERROR:
            szMessage = g_aszDiscMessages[iLanguage][4];
            break;
        case DVD_STATE_NO_DISK:
            szMessage = g_aszDiscMessages[iLanguage][1];
            break;
        case DVD_STATE_COVER_OPEN:
            szMessage = g_aszDiscMessages[iLanguage][0];
            break;
        case DVD_STATE_WRONG_DISK:
            szMessage = g_aszDiscMessages[iLanguage][2];
            break;
        case DVD_STATE_RETRY:
            szMessage = g_aszDiscMessages[iLanguage][3];
            break;
        }

        iStatus = DVDGetDriveStatus();
        TGFXBeforeRender();
        if (szMessage)
            DrawDiscErrorText(45, (g_oVideoState.m_oMode.efbHeight >> 1) - 36, szMessage);
        TGFXDoneRender();
    } while (!DVDCheckDisk());

    TGFXEndText();
}

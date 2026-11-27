// Unit 0x7F298260-0x7F29869C: TUtil (include/toshi/TUtil.h), as in
// OpenBarnyard's TUtil.cpp.

#include <new>
#include "toshi/TUtil.h"
#include "toshi/TLogFile.h"
#include "toshi/TFreeList.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include <string.h>

extern "C" {
void *memmove(void *a_pDst, const void *a_pSrc, unsigned int a_uiSize);
void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize);
}

// Not identified yet: what ToshiCreate and ToshiDestroy start and stop
// between the memory and the string pools (in OpenBarnyard the kernel
// interface and the file manager).
void fn_7F299B18() __asm__("fn_7F299B18");
void fn_7F299B78() __asm__("fn_7F299B78");
void fn_7F29C090() __asm__("fn_7F29C090");
void fn_7F29C108() __asm__("fn_7F29C108");

TUINT32 TUtil::s_aiCRC32LUT[256];

TBOOL TUtil::Create()
{
    new TUtil;
    ms_pSingleton->LogInitialise();
    ms_pSingleton->CRCInitialise();
    return TTRUE;
}

void TUtil::Destroy()
{
    ms_pSingleton->LogUninitialise();
    if (ms_pSingleton)
        delete ms_pSingleton;
}

TUtil::TUtil()
    : m_pDefaultLogFile(TNULL), m_pCurrentLogFile(TNULL), m_LogEmitter(this)
{
}

TUtil::~TUtil()
{
}

TBOOL TUtil::ToshiCreate(const TCHAR *a_szCommandLine, TUINT a_uiHeapSize, TUINT a_uiReservedSize)
{
    TMemory::Initialise(a_uiHeapSize, a_uiReservedSize);
    fn_7F299B18();
    fn_7F29C090();
    TUnk80196050::Create();
    Create();
    return TTRUE;
}

void TUtil::ToshiDestroy()
{
    TFreeList::DeinitialiseAll();
    Destroy();
    TUnk80196050::Destroy();
    fn_7F29C108();
    fn_7F299B78();
    TMemory::Deinitialise();
}

void *TUtil::MemCopy(void *a_pDst, const void *a_pSrc, TUINT a_uiSize)
{
    return memcpy(a_pDst, a_pSrc, a_uiSize);
}

void *TUtil::MemMove(void *a_pDst, const void *a_pSrc, TUINT a_uiSize)
{
    return memmove(a_pDst, a_pSrc, a_uiSize);
}

void *TUtil::MemSet(void *a_pDst, TINT a_iValue, TUINT a_uiSize)
{
    return memset(a_pDst, a_iValue, a_uiSize);
}

void TUtil::MemClear(void *a_pDst, TUINT a_uiSize)
{
    memset(a_pDst, 0, a_uiSize);
}

TBOOL TUtil::LogInitialise()
{
    m_pDefaultLogFile = TNULL;
    m_pCurrentLogFile = TNULL;
    return TFALSE;
}

void TUtil::LogUninitialise()
{
    if (GetCurrentLogFile())
        GetCurrentLogFile()->Close();

    if (m_pDefaultLogFile) {
        delete m_pDefaultLogFile;
        m_pDefaultLogFile = TNULL;
    }

    m_pCurrentLogFile = TNULL;
}

TLogFile *TUtil::GetCurrentLogFile()
{
    return ms_pSingleton->m_pCurrentLogFile;
}

// OpenBarnyard's LogSet. The game has no copy of it (the original linker
// left out functions nothing calls), but its string is in this file's
// .rodata before Log's; a never-emitted inline function writes it.
static inline void LogSet(TLogFile *a_pLogFile)
{
    TUtil::Log("Changing log file.");
    TUtil *pUtil = TUtil::ms_pSingleton;
    if (pUtil->m_pCurrentLogFile)
        pUtil->m_pCurrentLogFile->Close();
    pUtil->m_pCurrentLogFile = !a_pLogFile ? pUtil->m_pDefaultLogFile : a_pLogFile;
}

void TUtil::Log(const TCHAR *a_szFormat, ...)
{
    if (ms_pSingleton->m_pCurrentLogFile) {
        TCHAR szString[0x800];
        va_list vArgs;
        va_start(vArgs, a_szFormat);
        TStringManager::String8FormatV(szString, sizeof(szString), a_szFormat, vArgs);
        va_end(vArgs);

        GetCurrentLogFile()->Log(LogType_Info, "Toshi", "Kernel", szString);
        // A plain struct filled in field by field: with a constructor the
        // first store goes through a pointer to the object.
        LogEvent oEvent;
        oEvent.m_pFile = GetCurrentLogFile();
        oEvent.m_eType = LogType_Info;
        oEvent.m_szString = szString;
        ms_pSingleton->m_LogEmitter.Throw(&oEvent);
    }
}

void TUtil::CRCInitialise()
{
    TUINT32 uiCRC;
    TUINT32 uiPoly = 0xEDB88320;
    for (TINT i = 0; i < 256; i++) {
        uiCRC = i;
        for (TINT j = 8; j > 0; j--) {
            if (uiCRC & 1)
                uiCRC = (uiCRC >> 1) ^ uiPoly;
            else
                uiCRC >>= 1;
        }
        s_aiCRC32LUT[i] = uiCRC;
    }
}

TUINT32 TUtil::CRC32(void *a_pBuffer, TUINT32 a_uiLength)
{
    TUINT8 *pBytes = (TUINT8 *)a_pBuffer;
    TUINT32 uiCRC = 0;
    for (TUINT32 i = 0; i < a_uiLength; i++) { TUINT8 c = *pBytes++; uiCRC = (uiCRC >> 8) ^ s_aiCRC32LUT[c ^ (uiCRC & 0xff)]; }
    return ~uiCRC;
}

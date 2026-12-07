#ifndef TOSHI_TUTIL_H
#define TOSHI_TUTIL_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TEvent.h"

class TLogFile;

// Toshi's start-up, logging, memory and CRC helpers (0x18 bytes), as in
// OpenBarnyard's TUtil, without the log file itself: LogInitialise leaves
// both log files TNULL. The code is in src/toshi/TUtil.cpp. The TSingleton
// base takes the 4 bytes at 0x0.
class TUtil : public TSingleton<TUtil> {
public:
    enum LogType {
        LogType_Info,
        LogType_Warning,
        LogType_Error,
        LogType_Critical,
    };

    // What the log emitter throws.
    struct LogEvent {

        TLogFile *m_pFile;      // 0x0
        LogType m_eType;        // 0x4
        const TCHAR *m_szString; // 0x8
    };

    TUtil();
    ~TUtil();

    // Creates the instance, then the log and the CRC table.
    static TBOOL Create();
    // Closes the log and destroys the instance. Not in OpenBarnyard (its
    // LogUninitialise does both): the name is made up.
    static void Destroy();

    // Starts the engine: the memory, the kernel interface (unknown names),
    // the file manager, the string pools' holder and TUtil itself.
    // a_szCommandLine isn't used.
    static TBOOL ToshiCreate(const TCHAR *a_szCommandLine, TUINT a_uiHeapSize, TUINT a_uiReservedSize);
    static void ToshiDestroy();

    static void *MemCopy(void *a_pDst, const void *a_pSrc, TUINT a_uiSize);
    static void *MemMove(void *a_pDst, const void *a_pSrc, TUINT a_uiSize);
    static void *MemSet(void *a_pDst, TINT a_iValue, TUINT a_uiSize);
    // Returns memset's result: callers load the size before the address,
    // as for a call whose value is used.
    static void *MemClear(void *a_pDst, TUINT a_uiSize);

    // Returns TFALSE: there is no log file.
    TBOOL LogInitialise();
    void LogUninitialise();
    static TLogFile *GetCurrentLogFile();
    // Formats the text, writes it to the current log file and throws it to
    // the log emitter's listeners.
    static void Log(const TCHAR *a_szFormat, ...);

    void CRCInitialise();
    static TUINT32 CRC32(void *a_pBuffer, TUINT32 a_uiLength);

    // The CRC-32 table (a common symbol, so at the end of .bss).
    static TUINT32 s_aiCRC32LUT[256];

    TLogFile *m_pDefaultLogFile;   // 0x4
    TLogFile *m_pCurrentLogFile;   // 0x8
    TGenericEmitter m_LogEmitter;  // 0xC
};

#endif

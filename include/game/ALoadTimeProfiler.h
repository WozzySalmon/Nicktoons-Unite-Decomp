#ifndef GAME_ALOADTIMEPROFILER_H
#define GAME_ALOADTIMEPROFILER_H

#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TString8.h"
#include "toshi/TArray.h"
#include "toshi/THPTimer.h"

// Measures loading times (0xA8 bytes), as in OpenBarnyard
// (Source/ALoadTimeProfiler.h). Only the constructor and the destructor are
// in the game; the code is in src/game/ALoadTimeProfiler.cpp.
class ALoadTimeProfiler : public TObject, public TSingleton<ALoadTimeProfiler> {
    TDECLARE_CLASS();

public:
    ALoadTimeProfiler();
    virtual ~ALoadTimeProfiler();

    // The profiling functions were inline and are not in the game: GCC
    // wrote them out of line (with -fno-weak, every inline member function
    // of a class goes into the unit with its vtable), and the linker
    // removed them, leaving their strings in .rodata. Only the strings and
    // their order are known: these bodies just use them.
    void ProfileBegin(const TCHAR *a_szName, const TCHAR *a_szInfo) TSTRIPPED;
    void ProfileEnd() TSTRIPPED;
    void DumpToFile(TFLOAT a_fTime, const TCHAR *a_szName) TSTRIPPED;

    // Stands for whatever printed the strings.
    static void Print(const TCHAR *a_szFormat, ...) TSTRIPPED;

    THPTimer *m_pTimer;           // 0x08
    TINT m_iUnk0C;                // 0x0C
    TINT m_iUnk10;                // 0x10
    TCHAR m_aUnk14[0x80];         // 0x14
    TArray<TString8> m_aProfiles; // 0x94
    TBOOL m_bUnkA4;               // 0xA4
};

// The original has a zero word before each of the first two strings: an
// empty string and, as GCC merges equal strings, "\0" stand for them.
inline void ALoadTimeProfiler::ProfileBegin(const TCHAR *a_szName, const TCHAR *a_szInfo)
{
    Print("");
    Print("ALoadTimeProfiler::ProfileBegin: '%s' : '%s'", a_szName, a_szInfo);
}

inline void ALoadTimeProfiler::ProfileEnd()
{
    Print("\0");
    Print("ALoadTimeProfiler::ProfileEnd");
}

inline void ALoadTimeProfiler::DumpToFile(TFLOAT a_fTime, const TCHAR *a_szName)
{
    Print("Test String.\n\n");
    Print("%d%d%d_%d%d_%s");
    Print("   ");
    Print("LoadTime\tProfile Name\n");
    Print("------------------------------------\n\n");
    Print("%f", a_fTime);
    Print("\t%s\n", a_szName);
}

#endif

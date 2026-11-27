// Unit 0x7F28F0F4-0x7F28F4FC: Toshi's log file (OpenBarnyard's TLogFile.cpp;
// include/toshi/TLogFile.h).

#include <new>
#include "toshi/TLogFile.h"
#include "toshi/TFile.h"
#include "toshi/TStringManager.h"
#include "toshi/TMemory.h"
#include <string.h>

// Two strings nothing uses (in .sdata, after THPTimer's globals).
const TCHAR *lbl_8019600C = "DefUser";
const TCHAR *lbl_80196010 = "DefSys";

// The type names (OpenBarnyard's TUtil::LogTypeToString).
static const TCHAR *s_aszLogTypes[] __asm__("lbl_800B863C") = { "Info", "Warning", "Error" };

TLogFile::~TLogFile()
{
    Close();
}

TSTRIPPED void TLogFile::Create(const TCHAR *a_szFileName, const TCHAR *a_szStr2)
{
    m_pFile->CPrintf("Log created [%s]:[%s]: \n", a_szFileName, a_szStr2);
}

void TLogFile::Close()
{
    m_iLevel = 0;
    RecalcLevel();

    for (TINT i = 0; i < 3; i++)
        Print("%s count = %d\n", s_aszLogTypes[i], m_aiTypeCounts[i]);

    if (m_pFile != TNULL) {
        m_pFile->Destroy();
        m_pFile = TNULL;
    }
}

void TLogFile::Print(const TCHAR *a_szFormat, ...)
{
    if (m_pFile != TNULL) {
        TCHAR szString[1024];
        va_list vArgs;
        va_start(vArgs, a_szFormat);

        TStringManager::String8FormatV(szString, sizeof(szString), a_szFormat, vArgs);

        if (m_bAllowIndentation == TTRUE)
            m_pFile->CPrintf("%s%s", m_szLevelString, szString);
        else
            m_pFile->CPrintf(szString);
    }
}

// Gives "" when a_pString is TNULL. The original's form is unknown; this one
// gives its .rodata. GCC 2.95 writes an inline function's strings when it
// compiles the function, and a template's instance is compiled where it is
// first used, so "" comes between Log's two formats, as in the original. A
// "" written in Log itself is a second copy: Log's other "" goes through
// NotNull too (NotNull<TCHAR>(TNULL) folds to "").
template <class T>
inline const T *NotNull(const T *a_pString)
{
    return a_pString != TNULL ? a_pString : "";
}

void TLogFile::Log(TUtil::LogType a_eType, const TCHAR *a_szStr1, const TCHAR *a_szStr2, const TCHAR *a_szFormat, ...)
{
    if (m_pFile != TNULL) {
        va_list vArgs;
        va_start(vArgs, a_szFormat);

        TCHAR szTime[128];
        szTime[0] = '\0';

        if (m_bIsSimpleMode == TTRUE) {
            if (m_bAllowIndentation == TTRUE)
                m_pFile->CPrintf("%d [%s]: %s", m_iTotalLogCount, s_aszLogTypes[a_eType], m_szLevelString);
        } else {
            m_pFile->CPrintf("%d [%s] [%s]: %s: %s: %s", m_iTotalLogCount, s_aszLogTypes[a_eType], szTime, a_szStr1,
                             NotNull(a_szStr2), m_bAllowIndentation == TTRUE ? m_szLevelString : NotNull<TCHAR>(TNULL));
        }

        m_pFile->VCPrintf(a_szFormat, vArgs);
        m_pFile->CPrintf("\n");

        m_aiTypeCounts[a_eType]++;
        m_iTotalLogCount++;
    }
}

static inline const TINT &MinRef(const TINT &a_rA, const TINT &a_rB)
{
    return a_rA > a_rB ? a_rB : a_rA;
}

static inline const TINT &MaxRef(const TINT &a_rA, const TINT &a_rB)
{
    return a_rA < a_rB ? a_rB : a_rA;
}

void TLogFile::RecalcLevel()
{
    TINT iMax = 30;
    m_iLevel = MinRef(m_iLevel, iMax);
    TINT iMin = 0;
    m_iLevel = MaxRef(m_iLevel, iMin);

    m_szLevelString[0] = '\0';
    for (TINT i = 0; i < m_iLevel; i++)
        strcat(m_szLevelString, "\t");
}

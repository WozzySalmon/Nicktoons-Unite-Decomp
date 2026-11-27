#ifndef TOSHI_TLOGFILE_H
#define TOSHI_TLOGFILE_H

#include "toshi/TUtil.h"

class TFile;

// Toshi's log file (OpenBarnyard's TLogFile), 0x40 bytes. The game never
// creates one (TUtil::LogInitialise leaves both log files TNULL), so the
// linker left out its constructor and Create; their strings are still in
// .rodata. The code is in src/toshi/TLogFile.cpp.
class TLogFile {
public:
    ~TLogFile();

    // Writes the type counts ("%s count = %d\n") and closes the file.
    void Close();
    // Sets the indentation string from m_iLevel (0 to 30 tabs).
    void RecalcLevel();
    void Print(const TCHAR *a_szFormat, ...);
    // Writes one line: the line number, the type and the two strings, then
    // the formatted text.
    void Log(TUtil::LogType a_eType, const TCHAR *a_szStr1, const TCHAR *a_szStr2, const TCHAR *a_szFormat, ...);

    // Left out of the game (see above); only their strings are left.
    void Create(const TCHAR *a_szFileName, const TCHAR *a_szStr2);

    TFile *m_pFile;             // 0x0
    TINT m_iTotalLogCount;      // 0x4
    TBOOL m_bIsSimpleMode;      // 0x8
    TBOOL m_bAllowIndentation;  // 0xC
    TCHAR m_szLevelString[0x20]; // 0x10
    TINT m_iLevel;              // 0x30
    TINT m_aiTypeCounts[3];     // 0x34
};

#endif

// game/AConsoleVar.cpp (0x7F24584C-0x7F2458BC): AConsoleVar's constructors and destructor
// (include/game/AConsoleVar.h).

#include <new>
#include "toshi/TMemory.h"
#include "game/AConsoleVar.h"

AConsoleVar::AConsoleVar(const TCHAR *a_szName, TFLOAT a_fValue)
{
    m_eType = TYPE_FLOAT;
    m_szName = a_szName;
    m_fValue = a_fValue;
}

AConsoleVar::AConsoleVar(const TCHAR *a_szName, TINT a_iValue)
{
    m_eType = TYPE_INT;
    m_szName = a_szName;
    m_iValue = a_iValue;
}

AConsoleVar::AConsoleVar(const TCHAR *a_szName, bool a_bValue)
{
    m_eType = TYPE_BOOL;
    m_szName = a_szName;
    m_bValue = a_bValue;
}

AConsoleVar::~AConsoleVar()
{
}

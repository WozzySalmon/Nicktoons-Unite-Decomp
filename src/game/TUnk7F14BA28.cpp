// Unit 0x7F14BA28-0x7F14C018: TUnk7F14BA28, split from game/APropBubblePlatform.cpp.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "game/TUnk7F14BA28.h"

// The folder format of the table files (.sdata, pointing at this unit's
// .rodata, right after "bad_alloc").
const TCHAR *g_pszUnk80195BDC __asm__("lbl_80195BDC") = "data\\common\\%s";

extern TFLOAT *g_pfUnk80195C34 __asm__("lbl_80195C34");

void Unk7F18ADD0(const TCHAR *a_szFile) __asm__("fn_7F18ADD0");

void Unk7F18AE60() __asm__("fn_7F18AE60");

// ---------------------------------------------------------------------------
// TUnk7F14BA28: the "Powerup.trb" table.

TUnk7F14BA28::TUnk7F14BA28()
    : m_oTable(10, 0)
{
    Unk7F14BB1C("Powerup.trb");
}

TUnk7F14BA28::~TUnk7F14BA28()
{
    Unk7F18AE60();
}

TINT TUnk7F14BA28::Unk7F14BB1C(const TCHAR *a_szFile)
{
    TString8 str;
    str.Format(g_pszUnk80195BDC, a_szFile);
    Unk7F18ADD0(str);
    TFLOAT fValue;
    fValue = g_pfUnk80195C34[0];
    Unk7F14BBDC(6, &fValue);
    fValue = g_pfUnk80195C34[1];
    Unk7F14BBDC(7, &fValue);
    fValue = g_pfUnk80195C34[2];
    Unk7F14BBDC(8, &fValue);
    return 1;
}

void TUnk7F14BA28::Unk7F14BBDC(TINT a_iId, TFLOAT *a_pfValue)
{
    TUnk7F14BA28Entry oEntry;
    oEntry.m_fValue = *a_pfValue;
    oEntry.m_iId = a_iId;
    m_oTable.Push(oEntry);
}

TFLOAT TUnk7F14BA28::Unk7F14BEE8(TINT a_iId)
{
    TUnk7F14BA28Table::Iterator it = m_oTable.Find(TUnk7F14BA28Entry(a_iId));
    return it->m_fValue;
}

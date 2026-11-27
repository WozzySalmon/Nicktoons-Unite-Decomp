#ifndef TOSHI_TPSTRING8STATIC_H
#define TOSHI_TPSTRING8STATIC_H

#include "toshi/TPString8.h"

// A global pooled string with its text (0xC bytes). The constructor links it
// into a list, and InitialiseStatic gives every string in the list its pooled
// string once the pool exists (AApplication::CreateUnk59C4). The game has
// 638 of them, built in the static initialisers of 89 units. Not in the other
// Toshi games: the class and function names are made up. The code is at the
// start of src/toshi/TString.cpp.
class TPString8Static {
public:
    TPString8Static(const TCHAR *a_szString = TNULL);
    ~TPString8Static();

    static void InitialiseStatic(TPString8Pool *a_pPool);
    static void DeinitialiseStatic();

    // Sets the text (the game sets the strings of static arrays with it).
    void Unk7F29F33C(const TCHAR *a_szString) __asm__("fn_7F29F33C");

    static TPString8Static *ms_pHead;
    static TPString8Static *ms_pTail;
    // Set while the strings hold pooled strings. Nothing reads it.
    static TBOOL ms_bInitialised;

    TPString8 m_oString;        // 0x0
    const TCHAR *m_szString;    // 0x4
    TPString8Static *m_pNext;   // 0x8
};

#endif

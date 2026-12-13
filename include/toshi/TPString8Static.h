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
    void Unk7F29F33C(const TCHAR *a_szString);

    static TPString8Static *ms_pHead;
    static TPString8Static *ms_pTail;
    // Set while the strings hold pooled strings. Nothing reads it.
    static TBOOL ms_bInitialised;

    TPString8 m_oString;        // 0x0
    const TCHAR *m_szString;    // 0x4
    TPString8Static *m_pNext;   // 0x8
};

// An array of TPString8Static objects whose text is set from a table of
// strings, one at a time (Unk7F29F33C): GUI classes name their enumeration
// values this way. Made up; the original constructs the array, then sets
// each string in a loop in the same static initialiser.
template <TINT N>
class TPString8StaticArray {
public:
    TPString8StaticArray(const TCHAR *const *a_pNames)
    {
        for (TINT i = 0; i < N; i++)
            m_aStrings[i].Unk7F29F33C(a_pNames[i]);
    }

    const TPString8 &operator[](TINT a_iIndex) const { return m_aStrings[a_iIndex].m_oString; }

    TPString8Static m_aStrings[N];
};

#endif

#ifndef GAME_TUNK7F021D50_H
#define GAME_TUNK7F021D50_H

#include "game/ANamedAnimationSet.h"
#include "toshi/T2DList.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"

// One named model in the animation-breakpoint database (0x24 bytes): a list
// node, the model's name, and the named animation sets read from its TRB.
// Its constructor is fn_7F021D50; the destructor is fn_7F021D94 and is
// renamed in link.json (a destructor may not carry an __asm__ name).
class TFile;
class PProperties;
class TSkeleton;

// The value returned by the model manager's Unk7F05F088: a wrapper whose
// +4 pointer leads to the skeleton at +0x10.
class TUnk7F021D50Model {
public:
    TINT m_aUnk00;
    TUnk7F021D50Model *m_pUnk04;
    TINT m_aUnk08[2];
    TSkeleton *m_pUnk10;
};

// The counted-reference vector at an entry's +0xC: a count followed by four
// TRef slots. Its three out-of-line helpers are the original functions named
// fn_7F0228EC, fn_7F022900 and fn_7F0229A8.
class TUnk7F021D50Sets {
public:
    // TTRUE when a_rSets holds a_iCount sets (called as (0, sets)).
    static TBOOL Unk7F0228EC(TINT a_iCount, const TUnk7F021D50Sets &a_rSets);
    void Unk7F022900(const TRef<ANamedAnimationSet> &a_rSet);
    void Unk7F0229A8();

    TINT m_iCount;                            // 0x0
    TRef<ANamedAnimationSet> m_aSets[4];      // 0x4
};

class TUnk7F021D50 : public T2DList<TUnk7F021D50>::Node {
public:
    TUnk7F021D50();
    ~TUnk7F021D50();

    void Unk7F021E68(TFile *a_pFile, const TCHAR *a_szName);
    TBOOL Unk7F022520(PProperties *a_pProperties);
    void Unk7F0227B8();
    TRef<ANamedAnimationSet> Unk7F022808();
    typedef TRef<ANamedAnimationSet> SetRef;
    SetRef Unk7F022838(const TPString8 *a_pName);

    TPString8 m_strName;               // 0x8
    TUnk7F021D50Sets m_oSets;          // 0xC..0x1F
    TUnk7F021D50Model *m_pUnk20;      // 0x20
};

#endif

#ifndef GAME_TUNK7F1ACA78_H
#define GAME_TUNK7F1ACA78_H

#include "toshi/Defines.h"
#include "toshi/TString8.h"
#include "toshi/TUnk7F28DF4C.h"
#include "toshi/TVector3.h"
#include "toshi/T2Allocator.h"

// A block stack (game/Unk7F299EC0.cpp's class, 0x24 bytes) of TString8s.
// fn_7F1ACB80 and fn_7F1ACBB4 are this unit's copies of the two functions
// that look at its last item and push a string.
class TUnk7F1ACBStack {
public:
    void Push() __asm__("fn_7F299F38");
    void *Back() __asm__("fn_7F1ACB80");
    void PushBack(const TString8 &a_rString) __asm__("fn_7F1ACBB4");
    // Pops every string (in game/Unk7F1ABBCC.cpp).
    void Clear() __asm__("fn_7F1AC750");

    TINT m_iUnk00;
    TINT m_iItemSize;        // 0x4
    TINT m_iBlockItems;      // 0x8
    TINT m_iCount;           // 0xC
    TUINT8 m_aUnk10[0x10];   // 0x10: the block vector and the allocator
    void **m_ppBlocks;       // 0x20
};

// A box (TUnk7F28DF4C: centre and half extents) with a list of names after
// it (code in game/Unk7F1ACA78.cpp).
class TUnk7F1ACA78 : public TUnk7F28DF4C {
public:
    void Init(const TVector3 *a_pCentre, const TVector3 *a_pHalfExtents, const TCHAR *const *a_ppNames,
              TINT a_iNumNames) __asm__("fn_7F1ACA78");
    TBOOL Unk7F1ACB20(const TVector3 *a_pPoint) __asm__("fn_7F1ACB20");
    TUnk7F1ACBStack *GetNames() __asm__("fn_7F1ACB78");

    TUnk7F1ACBStack m_oNames; // 0x18
};

#endif

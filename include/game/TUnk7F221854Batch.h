#ifndef GAME_TUNK7F221854BATCH_H
#define GAME_TUNK7F221854BATCH_H

#include "toshi/TVector2.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

// The current view (the pointer lbl_80195E70): its clip planes and the four
// corner offsets the particle quads are built from.
struct TUnk7F221854View {
    TUINT8 m_aUnk00[0x80];        // 0x0
    TVector4 m_aPlanes[6];        // 0x80
    TUINT m_uiPlaneCount;         // 0xE0
    TUINT8 m_aUnkE4[0xC];         // 0xE4
    TVector4 m_aCorners[4];       // 0xF0: quad corners 0, 2, 1, 3
};
extern TUnk7F221854View *g_pUnk7F221854View __asm__("lbl_80195E70");

// The vertex range a batch writes into (only the end is known).
struct TUnk7F221854Range {
    TUINT8 m_aUnk00[0x14]; // 0x0
    TUINT16 m_uiEnd;       // 0x14
};

// A block of quad vertices handed out by fn_7F21E884, to be filled in and
// handed back with fn_7F21BF6C. Four vertices per quad.
struct TUnk7F221854Batch {
    TUINT8 m_aUnk00[0xC];          // 0x0
    TUnk7F221854Range *m_pRange;   // 0xC
    TUINT m_uiStart;               // 0x10
    TUINT8 m_aUnk14[0x38];         // 0x14
    TVector3 *m_pPositions;  // 0x4C: four vertices per quad
    TUINT *m_pColours;       // 0x50
    TVector2 *m_pUVs;        // 0x54
};
TUnk7F221854Batch *Unk7F21E884(TUnk7F221854View *a_pView, TUINT a_uiBytes, TINT a_iSize, TINT a_iUnk) __asm__("fn_7F21E884");
TINT Unk7F21C12C(TUnk7F221854Batch *a_pBatch, TUINT a_uiQuads) __asm__("fn_7F21C12C");
void Unk7F21BF6C(TUnk7F221854Batch *a_pBatch, TUINT a_uiBytes, TINT a_iUnk) __asm__("fn_7F21BF6C");

#endif

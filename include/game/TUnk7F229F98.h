#ifndef GAME_TUNK7F229F98_H
#define GAME_TUNK7F229F98_H

#include "game/TUnk7F221854.h"
#include "game/TUnkBlockTable.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"

class AModelInstance;

// The ribbon particle systems of .vmtext 0x7F229810-0x7F22C128. A ribbon is
// a ring of points (a position, a direction and an age each); new points go
// in at the head, points that have aged out leave at the tail, and the
// render draws a strip of quads along the ring. Address names; the code is
// in src/game/TUnk7F229F98.cpp; the derived classes are in TUnk7F229A0C.h and
// TUnk7F229810.h.

// "ribbon_particles" (0x90 bytes, vtable lbl_800A62E0, 21 slots).
class TUnk7F229F98 : public TUnk7F221854 {
public:
    TUnk7F229F98();
    virtual ~TUnk7F229F98();

    virtual TINT GetDataSize(TINT a_iCount) { return a_iCount * 2; } // slot 2
    virtual void SetCount(TINT a_iCount);         // slot 6
    virtual void InitParticles();                         // slot 12: clears the ages
    virtual void Reset();                         // slot 13
    virtual TBOOL Update(TFLOAT a_fDeltaTime);     // slot 14: ages the points
    virtual void Render();                         // slot 15: writes the strip
    virtual TBOOL IsType(const TString8 &a_rName) { return a_rName.Compare("ribbon_particles") == 0; } // slot 16
    virtual TUnk7F221854 *Create() { return new TUnk7F229F98(); } // slot 17
    virtual TINT GetType() { return 20; }         // slot 18
    virtual void Finish();                        // slot 21: let the ribbon run out

    // Adds a point at the head; -1 when the ring is full.
    TINT AddPoint(const TVector4 &a_rPosition, const TVector4 &a_rDirection);
    void SetFlag(TUINT16 a_usFlag, TBOOL a_bSet);
    void SetUnk80(TFLOAT a_fUnk);
    void SetPosition(TINT a_iIndex, const TVector4 &a_rPosition);
    TFLOAT GetAge(TINT a_iIndex);
    void SetAge(TINT a_iIndex, TFLOAT a_fAge);
    // The ring index a_uiOffset points after the tail.
    TUINT GetIndex(TUINT a_uiOffset);

private:
    // Zeroes the ring and the state (Unk12's and Reset's tail).
    void ClearState() TSTRIPPED; // inline below; no copy in the original

public:
    TUnkVec4Pages m_oPositions;   // 0x30
    TUnkVec4Pages m_oDirections;  // 0x40
    TUnkFloatPages m_oAges;       // 0x50
    TFLOAT m_fAgeRate;            // 0x60
    TFLOAT m_fWidth;              // 0x64
    TUINT m_uiHead;               // 0x68
    TUINT m_uiTail;               // 0x6C
    TUINT m_uiCapacity;           // 0x70
    TUINT16 m_usUnk74;            // 0x74: points faded in at the tail
    TUINT16 m_usUnk76;            // 0x76: points faded out at the head
    TUINT16 m_usFlags;            // 0x78
    TUINT32 m_uiColour;           // 0x7C
    TFLOAT m_fUnk80;              // 0x80: alpha scale
    TINT m_iUnk84;                // 0x84
    TUINT8 m_aUnk88[0x8];         // 0x88
};

inline void TUnk7F229F98::ClearState()
{
    m_uiUnk2 = 0;
    m_uiHead = 0;
    m_uiTail = 0;
    m_iUnk20 = 0;
    m_usUnk74 = 0;
    m_usUnk76 = 0;
    m_usFlags = 0;
    m_iUnk84 = 0;
}

#endif

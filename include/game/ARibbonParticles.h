#ifndef GAME_ARIBBONPARTICLES_H
#define GAME_ARIBBONPARTICLES_H

#include "game/AParticleSystemBase.h"
#include "game/TPagedArrayBlocks.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"

class AModelInstance;

// The ribbon particle systems of .vmtext 0x7F229810-0x7F22C128. A ribbon is
// a ring of points (a position, a direction and an age each); new points go
// in at the head, points that have aged out leave at the tail, and the
// render draws a strip of quads along the ring. The code is
// in src/game/ARibbonParticles.cpp; the derived classes are in AInterpRibbonParticles.h and
// ABoneRibbonParticles.h.

// "ribbon_particles" (0x90 bytes, vtable lbl_800A62E0, 21 slots).
class ARibbonParticles : public AParticleSystemBase {
public:
    ARibbonParticles();
    virtual ~ARibbonParticles();

    virtual TINT GetDataSize(TINT a_iCount) { return a_iCount * 2; } // slot 2
    virtual void SetCount(TINT a_iCount);         // slot 6
    virtual void InitParticles();                         // slot 12: clears the ages
    virtual void Reset();                         // slot 13
    virtual TBOOL Update(TFLOAT a_fDeltaTime);     // slot 14: ages the points
    virtual void Render();                         // slot 15: writes the strip
    virtual TBOOL IsType(const TString8 &a_rName); // slot 16
    virtual AParticleSystemBase *Create(); // slot 17
    virtual TINT GetType();         // slot 18
    virtual void Finish();                        // slot 21: let the ribbon run out

    // Inline, defined in game/AGhost.cpp, the only user.
    void SetLifetime(TFLOAT a_fLifetime);
    // Adds a point at the head; -1 when the ring is full.
    TINT AddPoint(const TVector4 &a_rPosition, const TVector4 &a_rDirection);
    void SetFlag(TUINT16 a_usFlag, TBOOL a_bSet);
    void SetAlphaScale(TFLOAT a_fAlphaScale);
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
    TFLOAT m_fAgeRate;            // 0x60: one over the points' lifetime in seconds
    TFLOAT m_fWidth;              // 0x64
    TUINT m_uiHead;               // 0x68
    TUINT m_uiTail;               // 0x6C
    TUINT m_uiCapacity;           // 0x70
    TUINT16 m_usTailFadePoints;            // 0x74: points faded in at the tail
    TUINT16 m_usHeadFadePoints;            // 0x76: points faded out at the head
    TUINT16 m_usFlags;            // 0x78
    TUINT32 m_uiColour;           // 0x7C
    TFLOAT m_fAlphaScale;              // 0x80: alpha scale
    TINT m_iFinishing;                // 0x84
    TUINT8 m_aUnk88[0x8];         // 0x88
};

inline void ARibbonParticles::ClearState()
{
    m_uiRenderCount = 0;
    m_uiHead = 0;
    m_uiTail = 0;
    m_iUnk20 = 0;
    m_usTailFadePoints = 0;
    m_usHeadFadePoints = 0;
    m_usFlags = 0;
    m_iFinishing = 0;
}

#endif

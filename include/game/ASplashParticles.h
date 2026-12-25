#ifndef GAME_ASPLASHPARTICLES_H
#define GAME_ASPLASHPARTICLES_H

#include "toshi/Defines.h"
#include "toshi/TArray.h"
#include "toshi/TVector4.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"
#include "game/AParticleQuadBatch.h"
#include "game/TPagedArrayBlocks.h"
#include "game/APagedParticles.h"

// A family of particle-system classes in .vmtext 0x7F221854-0x7F22C128: no
// TClass, no RTTI strings, a vtable pointer after the data (0x2C bytes in the
// base). The particles live in "paged" arrays: a table of up to 10 blocks,
// every block a power-of-two number of elements. When a table gives blocks
// back they go to a pool shared by every table of the same element type, and
// new blocks come from there.


// The class of this unit (constructor ASplashParticles::ASplashParticles, vtable
// _vt.16ASplashParticles, 28 slots; "splash_particles"), 0x120 bytes.
class ASplashParticles : public APagedParticles {
public:
    ASplashParticles();
    virtual ~ASplashParticles();

    virtual void SetCount(TINT a_iCount);              // slot 5
    virtual TBOOL IsInView();                            // slot 8
    virtual void InitParticles();          // slot 11
    virtual void Reset();          // slot 12
    virtual TBOOL Update(TFLOAT a_fDelta); // slot 13
    virtual TBOOL IsType(const TString8 &a_rName);        // slot 15
    virtual AParticleSystemBase *Create();                       // slot 16
    virtual TINT GetType();                               // slot 17
    virtual void SetGravityScale(TFLOAT a_fGravityScale);                 // slot 20
    virtual void SetColourStart(const TVector4 &a_rColour); // slot 21
    virtual void SetColourEnd(const TVector4 &a_rColour); // slot 22
    virtual void SetFlag8(TBOOL a_bSet);                  // slot 23
    virtual void SetFlag(TUINT16 a_usFlag, TBOOL a_bSet); // slot 24
    virtual void SetFlag10(TBOOL a_bSet);                 // slot 25
    virtual void SetFlag20(TBOOL a_bSet);                 // slot 26
    virtual void SetDuration(TFLOAT a_fDuration);                 // slot 27

    void Spawn(TUINT a_uiFrom, TUINT a_uiTo);
    // Inline in ASplashParticlesInline.h; TSTRIPPED: the original has no copy.
    TBOOL IsFlagSet(TUINT16 a_usFlag) TSTRIPPED;

    TUnkVec4Pages m_oVelocities;  // 0x70
    TVector4 m_vDirection;        // 0x80
    TFLOAT m_fSpawnRadius;              // 0x90
    TFLOAT m_fSpeed;              // 0x94
    TFLOAT m_fGravityScale;              // 0x98
    TINT m_iUnk9C;                // 0x9C
    TVector4 m_vColourStart;      // 0xA0
    TVector4 m_vColourEnd;        // 0xB0
    TFLOAT m_fDuration;              // 0xC0
    TINT m_iUnkC4;                // 0xC4
    TFLOAT m_fSpawnDuration;              // 0xC8
    TUINT16 m_usMaxCount;            // 0xCC
    TUINT16 m_usFirstNew;            // 0xCE
    TFLOAT m_fEndSizeSpread;              // 0xD0
    TFLOAT m_fStartSizeSpread;              // 0xD4
    TFLOAT m_fAgeSpread;              // 0xD8
    TFLOAT m_fVelocitySpread;              // 0xDC
    TFLOAT m_fSpeedSpread;              // 0xE0
    TFLOAT m_fUnkE4;              // 0xE4
    TFLOAT m_fTime;              // 0xE8
    TINT m_iUnkEC;                // 0xEC
    TVector4 m_vUnkF0;            // 0xF0
    TVector4 m_vUnk100;           // 0x100
    TFLOAT m_fVisibleRadius;             // 0x110
    TUINT16 m_usFlags;            // 0x114
    TUINT8 m_aUnk116[0xA];        // 0x116
};

#endif

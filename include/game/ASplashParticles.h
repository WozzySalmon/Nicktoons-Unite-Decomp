#ifndef GAME_ASPLASHPARTICLES_H
#define GAME_ASPLASHPARTICLES_H

#include "toshi/Defines.h"
#include "toshi/TArray.h"
#include "toshi/TVector4.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"
#include "game/AParticleQuadBatch.h"
#include "game/TPagedArrayBlocks.h"

// A family of particle-system classes in .vmtext 0x7F221854-0x7F22C128: no
// TClass, no RTTI strings, a vtable pointer after the data (0x2C bytes in the
// base). The particles live in "paged" arrays: a table of up to 10 blocks,
// every block a power-of-two number of elements. When a table gives blocks
// back they go to a pool shared by every table of the same element type, and
// new blocks come from there.


// The base (constructor AParticleSystemBase::AParticleSystemBase, vtable _vt.19AParticleSystemBase,
// 20 slots; the slots without a body here are pure virtual).
class AParticleSystemBase {
public:
    AParticleSystemBase() __asm__("__19AParticleSystemBase");
    virtual ~AParticleSystemBase();

    virtual TINT GetDataSize(TINT a_iUnk) __asm__("GetDataSize__19AParticleSystemBasei");           // slot 1: a_iUnk * 4
    virtual TUINT16 GetCount() __asm__("GetCount__19AParticleSystemBase");               // slot 2
    virtual TINT Unk7F2220C4() __asm__("Unk7F2220C4__19AParticleSystemBase");                      // slot 3: 0
    virtual void SetUnk2(TUINT16 a_usUnk) __asm__("SetUnk2__19AParticleSystemBaseUs");    // slot 4
    virtual void SetCapacity(TINT a_iCount) __asm__("SetCount__19AParticleSystemBasei");  // slot 5
    virtual TFLOAT GetDistanceFalloff() __asm__("GetDistanceFalloff__19AParticleSystemBase");                    // slot 6
    virtual void Unk7F2220E0(TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("Unk7F2220E0__19AParticleSystemBaseff"); // slot 7
    virtual TBOOL IsVisible() __asm__("IsInView__19AParticleSystemBase");                // slot 8
    virtual void SetUnk24(TINT a_iUnk) __asm__("SetUnk24__19AParticleSystemBasei");           // slot 9
    virtual TINT Unk7F2220E4() __asm__("Unk7F2220E4__19AParticleSystemBase");                     // slot 10: 0
    virtual void InitParticles() = 0;                                        // slot 11
    virtual void Reset() __asm__("Reset__19AParticleSystemBase");                     // slot 12
    virtual TBOOL Update(TFLOAT a_fDelta) = 0;                       // slot 13
    virtual void Render() = 0;                                        // slot 14
    virtual TBOOL IsType(const TString8 &a_rName) = 0;               // slot 15
    virtual AParticleSystemBase *Create() = 0;                              // slot 16
    virtual TINT GetType() = 0;                                      // slot 17
    virtual void *CreateSettings() __asm__("CreateSettings__19AParticleSystemBase");                    // slot 18: 0 (the effect classes return a list node)
    virtual void ApplySettings(void *a_pNode) __asm__("ApplySettings__19AParticleSystemBase");          // slot 19: ignores its argument (the effect classes take the list node)

    // Tests the sphere of radius a_fRadius round a_pvPosition against the
    // camera's frustum planes.
    TBOOL IsSphereVisible(TFLOAT a_fRadius, const TVector4 *a_pvPosition) __asm__("IsVisible__19AParticleSystemBasePC8TVector4f");

    // Texture coordinates of frame a_uiFrame of a sprite sheet laid out as
    // a_iLayout, into four corners (AParticleSystemBase.h declares it too).
    void GetFrameUVs(TVector2 *a_pUV0, TVector2 *a_pUV1, TVector2 *a_pUV2, TVector2 *a_pUV3, TUINT a_uiFrame, TINT a_iLayout);

    TUINT16 m_usCount;     // 0x0
    TUINT16 m_usRenderCount;      // 0x2
    TUINT8 m_aUnk4[0xC];   // 0x4
    TVector4 m_vPosition;  // 0x10
    TINT m_iUnk20;         // 0x20
    TINT m_iUnk24;         // 0x24
    TINT m_iUnk28;         // 0x28
};

// The middle class (constructor __15APagedParticles, destructor APagedParticles::~APagedParticles,
// vtable _vt.15APagedParticles): three paged arrays, for the positions, the ages and the
// colours of the particles.
class APagedParticles : public AParticleSystemBase {
public:
    APagedParticles();
    virtual ~APagedParticles();

    virtual void SetCapacity(TINT a_iCount) __asm__("SetCount__15APagedParticlesi"); // slot 5
    virtual void Unk7F2220E0(TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("Unk7F2220E0__15APagedParticlesff"); // slot 7
    virtual void InitParticles();                           // slot 11
    virtual void Reset() __asm__("Reset__15APagedParticles");                 // slot 12
    virtual TBOOL Update(TFLOAT a_fDelta);         // slot 13
    virtual void Render();                           // slot 14

    TUnkVec4Pages m_oPositions;   // 0x30
    TUnkFloatPages m_oAges;       // 0x40
    TUnkColourPages m_oColours;   // 0x50
    TFLOAT m_fUnk60;              // 0x60
    TFLOAT m_fUnk64;              // 0x64
    TFLOAT m_fUnk68;              // 0x68
    TINT m_iUnk6C;                // 0x6C
};

// The class of this unit (constructor ASplashParticles::ASplashParticles, vtable
// _vt.16ASplashParticles, 28 slots; "splash_particles"), 0x120 bytes.
class ASplashParticles : public APagedParticles {
public:
    ASplashParticles();
    virtual ~ASplashParticles();

    virtual void SetCapacity(TINT a_iCount);              // slot 5
    virtual TBOOL IsVisible();                            // slot 8
    virtual void InitParticles();          // slot 11
    virtual void Reset();          // slot 12
    virtual TBOOL Update(TFLOAT a_fDelta); // slot 13
    virtual TBOOL IsType(const TString8 &a_rName);        // slot 15
    virtual AParticleSystemBase *Create();                       // slot 16
    virtual TINT GetType();                               // slot 17
    virtual void SetUnk98(TFLOAT a_fUnk);                 // slot 20
    virtual void SetColourStart(const TVector4 &a_rColour); // slot 21
    virtual void SetColourEnd(const TVector4 &a_rColour); // slot 22
    virtual void SetFlag8(TBOOL a_bSet);                  // slot 23
    virtual void SetFlag(TUINT16 a_usFlag, TBOOL a_bSet); // slot 24
    virtual void SetFlag10(TBOOL a_bSet);                 // slot 25
    virtual void SetFlag20(TBOOL a_bSet);                 // slot 26
    virtual void SetUnkC0(TFLOAT a_fUnk);                 // slot 27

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

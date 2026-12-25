#ifndef GAME_APARTICLESYSTEMBASE_H
#define GAME_APARTICLESYSTEMBASE_H

#include "toshi/TArray.h"
#include "toshi/TMemory.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"

#include "game/AParticleQuadBatch.h"

class ASysMaterial;

class TString8;

// The base class of the particle quad renderers (constructor
// AParticleSystemBase::AParticleSystemBase, vtable _vt.19AParticleSystemBase): 0x30 bytes, vptr at
// 0x2C. Its slots 12 and 14 to 18 are pure. APagedParticles keeps the per-particle data in three
// paged arrays and writes the quads; its subclasses (further down the binary) supply the
// pure slots 16 to 18. The class names are made up from the constructors'
// addresses: no string or RTTI names them.
class AParticleSystemBase {
public:
    AParticleSystemBase();
    virtual ~AParticleSystemBase();                      // slot 1
    virtual TINT GetDataSize(TINT a_iCount);      // slot 2: bytes of a_iCount values
    virtual TUINT16 GetCount();                   // slot 3
    virtual TUINT GetMinCount();                   // slot 4
    virtual void SetRenderCount(TUINT a_uiCount);      // slot 5
    virtual void SetCount(TINT a_iCount);     // slot 6
    virtual TFLOAT GetDistanceFalloff();                 // slot 7
    virtual void Unk7F2220E0(TFLOAT a_fA, TFLOAT a_fB); // slot 8
    virtual TBOOL IsInView();                  // slot 9
    virtual void SetMaterial(ASysMaterial *a_pMaterial);       // slot 10
    virtual TINT Unk7F2220E4();                   // slot 11
    virtual void InitParticles() = 0;                    // slot 12: derived: gives every particle its start values
    virtual void Reset();                         // slot 13
    virtual TBOOL Update(TFLOAT a_fDeltaTime) = 0; // slot 14: derived: moves the particles
    virtual void Render() = 0;                     // slot 15
    virtual TBOOL IsType(const TString8 &a_rName) = 0; // slot 16: the type's name
    virtual AParticleSystemBase *Create() = 0;           // slot 17: a new system of the type
    virtual TINT GetType() = 0;                   // slot 18
    // Slot 19: a new AParticleSettingsNode of the type's settings (the effect loader
    // fills it in; TNULL here).
    virtual void *CreateSettings();
    // Slot 20: takes the settings from a list node (ignored here).
    virtual void ApplySettings(void *a_pNode);

    // Tests the sphere at a_pCentre (radius a_fRadius) against the planes of
    // the current view (AParticleManager::ms_pSingleton).
    TBOOL IsVisible(const TVector4 *a_pCentre, TFLOAT a_fRadius);

    // Texture coordinates of frame a_iFrame of a sprite sheet laid out as
    // a_iLayout, into four corners.
    void GetFrameUVs(TVector2 *a_pUV0, TVector2 *a_pUV1, TVector2 *a_pUV2, TVector2 *a_pUV3, TUINT a_uiFrame, TINT a_iLayout);

    TUINT16 m_uiCount;   // 0x0
    TUINT16 m_uiRenderCount;    // 0x2
    TUINT8 m_aUnk04[0xC]; // 0x4
    TVector4 m_vEmitPosition;   // 0x10
    TINT m_iUnk20;       // 0x20
    ASysMaterial *m_pMaterial; // 0x24
    TINT m_iUnk28;       // 0x28
}; // 0x2C of data, then the vptr: 0x30

#endif

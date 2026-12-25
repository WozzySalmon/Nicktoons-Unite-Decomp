#ifndef GAME_ARIBBONPARTICLESVIEW_H
#define GAME_ARIBBONPARTICLESVIEW_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The ribbon-particle effect returned by AParticleManager::TakeEffect for
// "interp_ribbon_particles". Its constructor AInterpRibbonParticles::~AInterpRibbonParticles stores
// the vtable lbl_800A6170 at +0x2C; the base of that table is lbl_800A62E0, whose slots
// 5, 9 and 20 have the same functions. No Toshi decomp names the class.
class ARibbonParticlesViewData {
public:
    TUINT16 m_uNumPoints;      // 0x0: AProjectileGhostFist reads it as a count
    TUINT8 m_aUnk02[0xE];  // 0x2..0xF
    TVector4 m_vPosition;     // 0x10
    TUINT8 m_aUnk20[0xC];  // 0x20..0x2B
};

class ARibbonParticlesView : public ARibbonParticlesViewData {
public:
    // Members whose code is still the original's, named after their own
    // functions; the pickup calls all three with the effect as r3.
    void SetAlphaScale(TFLOAT a_fValue) __asm__("SetAlphaScale__16ARibbonParticlesf");
    void SetInterval(TFLOAT a_fValue) __asm__("SetInterval__22AInterpRibbonParticlesf");
    void SetFlag(TINT a_iFlag, TBOOL a_bSet) __asm__("SetFlag__16ARibbonParticlesUsi");
    // AGhost attaches the ribbon to a bone of its weapon's model and sets two
    // flags (ABoneRibbonParticles::SetBone, AInterpRibbonParticles::SetInterpFlag).
    void SetBone(class AModelInstance *a_pModel, TINT a_iBone) __asm__("SetBone__20ABoneRibbonParticlesP14AModelInstancei");
    void SetInterpFlag(TBOOL a_bUnk1, TBOOL a_bUnk2) __asm__("SetInterpFlag__22AInterpRibbonParticlesii");
    // The ribbon's ring of sampled points, as called by AProjectileGhostFist.
    TINT AddPoint(const TVector4 &a_rVec1, const TVector4 &a_rVec2) __asm__("AddPoint__16ARibbonParticlesRC8TVector4T1");
    void SetPosition(TINT a_iIndex, const TVector4 &a_rVec) __asm__("SetPosition__16ARibbonParticlesiRC8TVector4");
    TFLOAT GetAge(TINT a_iIndex) __asm__("GetAge__16ARibbonParticlesi");
    void SetAge(TINT a_iIndex, TFLOAT a_fValue) __asm__("SetAge__16ARibbonParticlesif");
    TINT GetIndex(TINT a_iIndex) __asm__("GetIndex__16ARibbonParticlesUi");

    // The original's .rodata keeps these two effect names before this
    // unit's floats: inline members whose code the linker removed. The
    // vtable's slot 15 is the name-comparison function (AInterpRibbonParticles::IsType for
    // "interp_ribbon_particles", ARibbonParticles::IsType for "ribbon_particles").
    const TCHAR *UnkStripped1() TSTRIPPED;
    const TCHAR *UnkStripped2() TSTRIPPED;

    // The vtable at +0x2C is introduced by this class, so its slots are
    // declared here with the functions the original table holds. Slots not
    // called by the pickup keep their function's address as their name.
    virtual void Unk7F229A9C() = 0; // slot 0
    virtual void Unk7F22C054() = 0; // slot 1
    virtual void Unk7F2220BC() = 0; // slot 2
    virtual void Unk7F2220C4() = 0; // slot 3
    virtual void Unk7F2220CC() = 0; // slot 4
    virtual void Unk7F22A928(TINT a_iUnk) = 0; // slot 5: gets 0x64
    virtual void GetDistanceFalloff() = 0; // slot 6
    virtual void Unk7F2220E0() = 0; // slot 7
    virtual void IsInView() = 0; // slot 8
    virtual void Unk7F2218E0(TINT a_iUnk) = 0; // slot 9: gets a bone index
    virtual void Unk7F2220E4() = 0; // slot 10
    virtual void Unk7F229ACC() = 0; // slot 11
    virtual void Unk7F229B08() = 0; // slot 12
    virtual void Unk7F229BAC() = 0; // slot 13
    virtual void Unk7F22B7A0() = 0; // slot 14
    virtual void Unk7F229F24() = 0; // slot 15
    virtual void Unk7F229F5C() = 0; // slot 16
    virtual void Unk7F229F90() = 0; // slot 17
    virtual void CreateSettings() = 0; // slot 18
    virtual void ApplySettings() = 0; // slot 19
    virtual void Unk7F229B44() = 0; // slot 20: stops the effect
};

// The effect's own data starts after the interface's vptr at 0x30.
class ARibbonParticlesEffectView : public ARibbonParticlesView {
public:
    TUINT8 m_aUnk30[0x30];        // 0x30..0x5F
    // m_fFadeSpeed is the points' age rate: one over their lifetime in seconds.
    void SetLifetime(TFLOAT a_fLifetime) { m_fFadeSpeed = 1.0f / a_fLifetime; }
    TFLOAT m_fFadeSpeed;              // 0x60
    TFLOAT m_fWidth;              // 0x64
    TUINT8 m_aUnk68[0xC];         // 0x68..0x73
    TUINT16 m_uUnk74;
    TUINT16 m_uUnk76;
    TUINT8 m_aUnk78[4];           // 0x78..0x7B
    TUINT32 m_uColour;             // 0x7C
    TUINT8 m_aUnk80[0x10];        // 0x80..0x8F
    TVector4 m_vDirection;            // 0x90
    TFLOAT m_fUnkA0;              // 0xA0
};

// UnkStripped1 and UnkStripped2 are defined in APickupSolid.cpp (their
// strings are in its .rodata; here they would leak into every includer).

#endif

#ifndef GAME_AGENERICPARTICLES_H
#define GAME_AGENERICPARTICLES_H

// The "ParticleSystemType" effect (game/AGenericParticles.cpp). The particle
// manager (game/AParticleManager.cpp) includes it too: both pool the inline
// IsType's "ParticleSystemType" right after the header strings.
#include "game/AParticleSettingsNode.h"
#include "game/ASplashParticles.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TString8.h"

// The node of the "ParticleSystemType" effects (vtable _vt.24AGenericParticleSettings, 0x140
// bytes).
class AGenericParticleSettings : public AParticleSettingsNode {
public:
    virtual ~AGenericParticleSettings() {}
    virtual void V1(const PProperties *a_pProperties);
    virtual void V2(TUINT32 a_uiColour);

    TUINT8 m_aUnk1C[4];       // 0x1C: the type record is 8-byte aligned
    AParticleSystemType m_oType; // 0x20
};

// What an effect hands its system back to (the object at 0x1D0 of the
// effect; vtable _vt.20AParticleSystemOwner).
class AParticleSystemOwner {
public:
    virtual ~AParticleSystemOwner() {}
    virtual void V1(AParticleSystemGeneric *a_pSystem) = 0;

    // Nothing in the game calls this: the original has the destructor and
    // the vtable (_vt.20AParticleSystemOwner) because some stripped code did.
    void Unused() TSTRIPPED;
};

// The effect (constructor AGenericParticles::AGenericParticles, vtable _vt.17AGenericParticles,
// 0x1E0 bytes): a quad renderer that only carries an AParticleSystemGeneric at 0x30.
class AGenericParticles : public AParticleSystemBase {
public:
    AGenericParticles();
    virtual ~AGenericParticles();

    virtual TBOOL IsVisible();                 // slot 8
    virtual void InitParticles();                      // slot 11
    virtual void Reset();                      // slot 12
    virtual TBOOL Update(TFLOAT a_fDelta);      // slot 13
    virtual void Render();                      // slot 14
    virtual TBOOL IsType(const TString8 &a_rName) { return a_rName.Compare("ParticleSystemType") == 0; } // slot 15
    virtual AParticleSystemBase *Create() { return new AGenericParticles(); }          // slot 16
    virtual TINT GetType() { return 0x64; }                                // slot 17
    virtual void *CreateSettings() { return new AGenericParticleSettings(); }                   // slot 18
    virtual void ApplySettings(void *a_pNode);         // slot 19

    AParticleSystemGeneric m_oSystem;      // 0x30
    AParticleSystemOwner *m_pNode;            // 0x1D0
    TUINT8 m_aUnk1D4[0xC];             // 0x1D4
};

#endif

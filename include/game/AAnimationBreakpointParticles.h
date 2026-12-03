#ifndef GAME_AANIMATIONBREAKPOINTPARTICLES_H
#define GAME_AANIMATIONBREAKPOINTPARTICLES_H

#include "game/AAnimationBreakpoint.h"
#include "game/AModelInstance.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TNodeList.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "game/AParticleSystemGeneric.h"

class AAnimatableObject;
class AParticle;

extern TPString8 lbl_80197168 __asm__("lbl_80197168");

// The manager of particle effects (its unit is still the original's code).
// Only the function that creates an effect is known here; its name and the
// other arguments are unknown, so they keep their address names.
class TUnk7F21D4E8 {
public:
    AParticleSystemGeneric *Unk7F21D4E8(const TPString8 &a_rName, const TVector4 &a_rcPosition, const TVector4 &a_rcDirection, TBOOL a_bUnk) __asm__("fn_7F21D4E8");
    // APickupSolid looks up an effect by name and then a bone inside it.
    void *Unk7F21D3C0(const TCHAR *a_szName, TBOOL a_bUnk) __asm__("fn_7F21D3C0");
    TINT Unk7F21D230(const TCHAR *a_szName) __asm__("fn_7F21D230");
    // Takes back a particle (AParticleEmitter's destructor passes each of
    // its particles to it).
    // Hands out a free particle, or TNULL (AParticleEmitter::Unk7F233E44).
    AParticle *Unk7F21FC34() __asm__("fn_7F21FC34");
    void Unk7F21FCEC(AParticle *a_pParticle) __asm__("fn_7F21FCEC");
    // Which kind of effect a type name is (0 to 4, 1 when unknown).
    TINT Unk7F21C73C(const TPString8 &a_rName) __asm__("fn_7F21C73C");

    TUINT8 m_aUnk00[0x58];
    TNodeList<AParticle> m_oFreeParticles; // 0x58
    TUINT8 m_aUnk68[0xF0 - 0x68];
    TVector4 m_vUnkF0;   // 0xF0: the four corners of a flat particle
    TVector4 m_vUnk100;  // 0x100
    TVector4 m_vUnk110;  // 0x110
    TVector4 m_vUnk120;  // 0x120

    static TUnk7F21D4E8 *ms_pSingleton __asm__("lbl_80195DF0");
};

// The object at AAnimationBreakpointParticles+0x8. Its three functions only
// need that address, so their names are their addresses.
class TUnk7F026294 {
public:
    TUnk7F026294() __asm__("fn_7F026294");
    TBOOL Unk7F0262A0(const PProperties *a_pProperties) __asm__("fn_7F0262A0");
    AAnimatableObject *Unk7F026334(AAnimatableObject *a_pObject) __asm__("fn_7F026334");

    TPooledString8 *m_pUnk00;
    TPString8 m_strUnk04;
};

// Starts a sprite or static particle effect ("Mode" is "Sprite" or "Static")
// at a bone ("Bone", "DoubleSided") of the object, as in OpenBarnyard's
// AAnimationBreakpointSoundParticle's Execute. 0x20 bytes. Its destructor is
// inline (its code is after the static initialiser in the original unit).
class AAnimationBreakpointParticles : public AAnimationBreakpoint {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointParticles();

    virtual TBOOL Create(const PProperties *a_pProperties) __asm__("fn_7F026400");
    virtual void Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime) __asm__("fn_7F026500");

    TUnk7F026294 m_oUnk08;             // 0x8
    TINT m_iMode;                      // 0x10
    TPString8 m_strUnk14;              // 0x14
    TPString8 m_strUnk18;              // 0x18
    AParticleSystemGeneric *m_pEffect;           // 0x1C
};

#endif

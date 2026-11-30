#ifndef GAME_AANIMATIONBREAKPOINTPARTICLES_H
#define GAME_AANIMATIONBREAKPOINTPARTICLES_H

#include "game/AAnimationBreakpoint.h"
#include "game/AModelInstance.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class AAnimatableObject;

extern TPString8 lbl_80197168 __asm__("lbl_80197168");

// The manager of particle effects (its unit is still the original's code).
// Only the function that creates an effect is known here; its name and the
// other arguments are unknown, so they keep their address names.
class TUnk7F21D4E8 {
public:
    void *Unk7F21D4E8(const TPString8 &a_rName, const TVector4 &a_rcPosition, const TVector4 &a_rcDirection, TBOOL a_bUnk) __asm__("fn_7F21D4E8");
    // APickupSolid looks up an effect by name and then a bone inside it.
    void *Unk7F21D3C0(const TCHAR *a_szName, TBOOL a_bUnk) __asm__("fn_7F21D3C0");
    TINT Unk7F21D230(const TCHAR *a_szName) __asm__("fn_7F21D230");
    class TUnk7F22CE88Obj *Unk7F22CE88Ex(const TPString8 &a_rName) __asm__("fn_7F22CE88");

    TUINT8 m_aUnk00[0xF0];
    TVector4 m_vUnkF0;   // 0xF0: the four corners of a flat particle
    TVector4 m_vUnk100;  // 0x100
    TVector4 m_vUnk110;  // 0x110
    TVector4 m_vUnk120;  // 0x120

    static TUnk7F21D4E8 *ms_pSingleton __asm__("lbl_80195DF0");
};

// The effect this breakpoint starts. Both functions belong to it: one makes
// it follow a bone and the other stops it.
class TUnk7F22CE90 {
public:
    void Unk7F22CE90(AModelInstance *a_pModel, TINT a_iBone, TBOOL a_bUnk1, TBOOL a_bUnk2) __asm__("fn_7F22CE90");
    void Unk7F22CF78() __asm__("fn_7F22CF78");

    TUINT8 m_aUnk00[0x20]; // 0x00..0x1F
    TVector4 m_vUnk20;     // 0x20: the seeker missile sets it from its position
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
    TUnk7F22CE90 *m_pEffect;           // 0x1C
};

#endif

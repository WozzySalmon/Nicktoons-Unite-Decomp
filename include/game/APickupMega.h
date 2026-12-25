#ifndef GAME_APICKUPMEGA_H
#define GAME_APICKUPMEGA_H

#include "game/APickupSphere.h"
#include "game/ABoneGlow.h"
#include "game/AAnimatableObject.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class TPString8;
class TUnk7F18AF44;
class ANamedAnimation;

// The 0x2E0-byte parent of APickupMegaHealth. Its unit is game/APickupMega.cpp;
// its constructor is APickupMega::APickupMega and its destructor APickupMega::~APickupMega (renamed
// to _._11APickupMega). Its vtable is _vt.11APickupMega: the overrides below are the
// ones tools/vtdecl.py prints against APickupSphere's _vt.13APickupSphere. Its TClass
// is configured with APickupSphere as the parent.
class APickupMega : public APickupSphere {
    TDECLARE_CLASS();

public:
    APickupMega(TINT a_iMessage, const TString8 &a_rStr1, const TString8 &a_rStr2,
                const TVector4 &a_rVector, TPString8 *a_pStr, const TString8 &a_rStr3,
                TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3);
    ~APickupMega();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    virtual void PreRenderUpdate(); // slot 22
    virtual void OnCollected(); // slot 72
    virtual void Activate(); // slot 77
    virtual void Deactivate(); // slot 78
    virtual void SetPickupFrozen(TINT a_iFrozen); // slot 79

private:
    void CreateAnimations();

public:
    // The constructor stores AAnimatableObjectManager::CreateObjectFromType's result here (stw r3,
    // 0x240), and APickupUnlimitedPower reads the counted model through it (lwz 0x240,
    // then lwz 0x3C): a pointer, not an embedded object.
    AAnimatableObject *m_pAnimatable;    // 0x240
    ANamedAnimation *m_pAnimation; // 0x244: its named animation
    ABoneGlow m_aGlows[7]; // 0x248..0x2D3
    TFLOAT m_fGlowTime;          // 0x2D4
    TUINT8 m_aUnk2D8[8];       // 0x2D8..0x2DF
};

#endif

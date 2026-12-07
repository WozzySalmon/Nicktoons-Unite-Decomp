#ifndef GAME_APROPINTERACTABLE_H
#define GAME_APROPINTERACTABLE_H

#include "game/TUnk7F168064.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/APropTravelator.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "toshi/TRef.h"
#include "toshi/T2Array.h"
#include "toshi/TQuaternion.h"

class TUnk7F022F6C;
class TUnk7F069E78;
class TUnk7F068444;
class AModelInstance;
class TUnk7F1610D0;

enum TUnk7F16810C { TUnk7F16810C_0 = 0, TUnk7F16810C_1 = 1 };

// The flags word at 0x1D0 (a one-word bit set). The constructor clears it
// with a loop that counts down. The setters and tests take a mask; the
// setters index the word with a local 0 (the original's `li r9, 0; lwzx`).
struct TUnk7F161D0 {
    TUnk7F161D0()
    {
        for (TINT i = 0; i >= 0; i--)
            m_au[i] = 0;
    }
    // Sets (a_eOn != 0) or clears the bits of a_uiMask. The clear indexes
    // the word with a_eOn, which is how the original's code reads the word
    // through a zero index register (`li r9, 0; lwzx`).
    void SetFlag(TUINT32 a_uiMask, TUnk7F16810C a_eOn)
    {
        if (a_eOn)
            m_au[0] |= a_uiMask;
        else
            m_au[a_eOn] &= ~a_uiMask;
    }
    // Sets or clears bit a_iBit (TBitField::Set's form: the word index
    // a_iBit / 32 stays in a register, `li r9, 0; lwzx`).
    void Set(TINT a_iBit, TBOOL a_bSet)
    {
        TUINT32 uiBit = 1 << (a_iBit % 32);
        if (a_bSet)
            m_au[a_iBit / 32] |= uiBit;
        else
            m_au[a_iBit / 32] &= ~uiBit;
    }
    // TTRUE when bit a_iBit is set (TBitField::IsSet's form).
    TBOOL IsBitSet(TINT a_iBit) const
    {
        return (m_au[a_iBit / 32] & (1 << (a_iBit % 32))) != 0;
    }
    // TTRUE when any bit of a_uiMask is set.
    TBOOL IsSet(TUINT32 a_uiMask) const
    {
        TBOOL b = TTRUE;
        if (!(m_au[0] & a_uiMask))
            b = TFALSE;
        return b;
    }
    TUINT32 m_au[1];
};

// A general-purpose world prop with a large set of properties read from its
// "properties" object: weight, hit points, destruction delays, animation and
// trigger names, lists of classes it interacts with and shrink behaviour.
// 0x370 bytes, 16-aligned. Its unit is game/APropInteractable.cpp.
class APropInteractable : public TUnk7F168064 {
    TDECLARE_CLASS();

public:
    APropInteractable(TINT a_iUnk1 = 0, TINT a_iUnk2 = 0);
    virtual ~APropInteractable(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F1631EC"); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual TINT Unk7F084614(); // slot 17
    virtual void Unk7F08461C(TINT a_iUnk); // slot 18
    virtual void Unk7F083C50(); // slot 22
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F164BF8"); // slot 33
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties); // slot 34 and TUnk7F13ED24 slot 2
    virtual void Unk7F084654(); // slot 35
    virtual TFLOAT Unk7F082CE0(); // slot 36
    virtual TINT Unk7F084664(); // slot 40
    virtual TINT Unk7F08466C(); // slot 41
    virtual TINT Unk7F084674(); // slot 42
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
    virtual TINT Unk7F084688(); // slot 45
    virtual TBOOL Unk7F084694(); // slot 47
    virtual TBOOL Unk7F08469C(); // slot 48
    virtual TBOOL Unk7F0846A4(ANTWorldEntity *a_pOther); // slot 49
    virtual TINT Unk7F08470C(); // slot 56
    virtual void Unk7F083758(TVector4 &a_rOut); // slot 57
    virtual void Unk7F084714(TINT a_iUnk); // slot 58
    virtual void Unk7F084718(); // slot 59
    virtual void Unk7F082B04(const TVector4 &a_rcColour); // slot 66
    virtual TFLOAT Unk7F08479C(); // slot 69

    virtual void Unk84(TINT a_iUnk); // slot 84
    virtual TBOOL Unk85(); // slot 85, inline
    virtual TBOOL Unk86(); // slot 86, inline
    virtual void Unk87(); // slot 87
    virtual TINT Unk88(); // slot 88 (TUnk7F0895D8 tests the result)
    virtual TBOOL Unk89(TINT a_iAttack); // slot 89
    virtual TBOOL Unk90(); // slot 90, inline
    virtual void Unk91(TUnk7F16810C a_eUnk); // slot 91, inline
    virtual void Unk92(TUnk7F16810C a_eUnk); // slot 92, inline
    virtual TUnk7F1610D0 *Unk93(); // slot 93, inline: m_iUnk2D8
    virtual TBOOL Unk94(TINT a_iUnk); // slot 94: sets m_iUnk2D8 if it's 0
    virtual void Unk95(TUnk7F16810C a_eUnk); // slot 95, inline
    // Tells the entities in the splash radius (m_fUnk1B8) that it hit them.
    virtual void Unk96(); // slot 96
    virtual TINT Unk97(); // slot 97, inline

    void Unk7F163144();
    void Unk7F164210(TFLOAT a_fDeltaTime) __asm__("fn_7F164210");
    void Unk7F164960(TFLOAT a_fDeltaTime) __asm__("fn_7F164960");
    TBOOL Unk7F1657C0(TObject *a_pObject);
    TBOOL Unk7F167960(TObject *a_pObject, TClassVector *a_pList);
    // Throws m_iUnk244 pickups of kind m_iUnk246 towards the player a_pUnk
    // stands for.
    void Unk7F165860(TINT a_iUnk) __asm__("fn_7F165860");
    // Plays the named animation (when the name isn't empty) and keeps its
    // length; a prop at rest goes to state 8.
    void Unk7F165A68(TPString8 a_strName);
    void Unk7F165B34();
    void Unk7F165B70();
    void Unk7F165CB4();
    TINT Unk7F1666A0();
    void Unk7F1669A0();
    // The index of a size name ("Small", "Medium", "Large"; 0 if none).
    TINT Unk7F166A9C(const TCHAR *a_szName);
    void Unk7F166B04();
    void Unk7F166C10();
    void Unk7F166D54();
    void Unk7F1670AC() __asm__("fn_7F1670AC");
    // Sets m_iUnk348 to the index of a material name ("default", "barrel",
    // "wood", ...).
    void Unk7F167048(const TCHAR *a_szName);
    TFLOAT Unk7F167690();
    // TTRUE when nothing collides at the prop's position.
    TBOOL Unk7F16770C();
    // The snap-to prop (APropSnapTo) in reach of the entity at 0x184, if any.
    ANTWorldEntity *Unk7F167B6C() __asm__("fn_7F167B6C");
    // TTRUE when a_rcPos is inside the box a_rcCentre +- a_rcExtent.
    TBOOL Unk7F167CCC(const TVector4 &a_rcPos, const TVector4 &a_rcCentre, const TVector4 &a_rcExtent);
    TVector4 m_vUnk170; // 0x170
    TFLOAT m_fUnk180; // 0x180, "ObjectWeight"
    ANTWorldEntity *m_pUnk184; // 0x184
    TUINT8 m_aUnk188[8]; // 0x188..0x18F
    TVector4 m_vUnk190; // 0x190
    TINT m_iUnk1A0; // 0x1A0: state machine
    TFLOAT m_fUnk1A4; // 0x1A4, "Respawn"
    TFLOAT m_fUnk1A8; // 0x1A8
    TFLOAT m_fUnk1AC; // 0x1AC
    TFLOAT m_fUnk1B0; // 0x1B0
    TINT16 m_iUnk1B4; // 0x1B4, "HitPoints"
    TINT16 m_iUnk1B6; // 0x1B6
    TFLOAT m_fUnk1B8; // 0x1B8, "SplashDamageRadius"
    TINT16 m_iUnk1BC; // 0x1BC, "SplashDamage"
    TUINT8 m_aUnk1BE[2]; // 0x1BE..0x1BF
    TFLOAT m_fUnk1C0; // 0x1C0
    TUINT8 m_aUnk1C4[4]; // 0x1C4..0x1C7
    TFLOAT m_fUnk1C8; // 0x1C8, "DestructionDelay"
    TFLOAT m_fUnk1CC; // 0x1CC
    TUnk7F161D0 m_oFlags1D0; // 0x1D0: flags
    TINT m_iType1D4; // 0x1D4
    TPString8 m_strUnk1D8; // 0x1D8: an animation name
    TPString8 m_strUnk1DC; // 0x1DC
    TPString8 m_strUnk1E0; // 0x1E0: the animation played on touch
    TPString8 m_strUnk1E4; // 0x1E4: the animation played on slot 43
    TPString8 m_strUnk1E8; // 0x1E8
    TFLOAT m_fUnk1EC; // 0x1EC
    TFLOAT m_fUnk1F0; // 0x1F0: shrink timer
    TRef<AModelInstance> m_pFilter1F4; // 0x1F4
    TUnk7F068444 *m_pFilter1F8; // 0x1F8
    TUnk7F068444 *m_pUnk1FC; // 0x1FC: the collision object to put back at 0x20
    TINT m_iUnk200; // 0x200: shrink state
    TUINT8 m_aUnk204[0xC]; // 0x204..0x20F
    TVector4 m_vUnk210; // 0x210: shrink scale
    TFLOAT m_fUnk220; // 0x220
    TFLOAT m_fUnk224; // 0x224
    TUINT8 m_aUnk228[8]; // 0x228..0x22F
    TVector4 m_vUnk230; // 0x230
    TFLOAT m_fUnk240; // 0x240
    TINT16 m_iUnk244; // 0x244, "NoOfPickups"
    TINT16 m_iUnk246; // 0x246, "PickupType"
    TINT m_iUnk248; // 0x248
    TPString8 m_strPickupTarget24C; // 0x24C, "PickupTarget"
    ANTWorldEntity *m_pUnk250; // 0x250: the entity named by "PickupTarget"
    TClassVector m_oClasses254; // 0x254, "CanTriggerOnTouch"
    TClassVector m_oClasses26C; // 0x26C, "CanTriggerOnSpecialAttack"
    TClassVector m_oClasses284; // 0x284, "CanDamageOnAttack"
    TClassVector m_oClasses29C; // 0x29C, "CanAnimateOnAttack"
    TINT m_iUnk2B4; // 0x2B4, "CauseDamageOnTouch"
    TFLOAT m_fUnk2B8; // 0x2B8
    TINT16 m_iUnk2BC; // 0x2BC: number of random animations
    TUINT8 m_aUnk2BE[2]; // 0x2BE..0x2BF
    TString8 m_strUnk2C0; // 0x2C0
    TFLOAT m_fUnk2CC; // 0x2CC, "MaxRandomAnimTime"
    TFLOAT m_fUnk2D0; // 0x2D0, "MinRandomAnimTime"
    TFLOAT m_fUnk2D4; // 0x2D4, "InitialDelayRandomAnim"
    // 0x2D8: a TUnk7F1610D0 told about slot-33 events (its slot 179). An
    // integer, not a pointer: with a pointer member the constructor's code
    // differs (the flag stores lose their base register).
    TINT m_iUnk2D8;
    T2Array<TPString8, 5> m_aAnimations2DC; // 0x2DC..0x2EF, "RandomAnimations"
    TUnk7F022F6C *m_apAnimations2F0[5]; // 0x2F0..0x303: built from m_aAnimations2DC
    TUnk7F022F6C *m_pAnimation304; // 0x304
    TFLOAT m_fUnk308; // 0x308: ghost alpha timer
    ANTWorldEntity *m_pUnk30C; // 0x30C: an entity the prop is moving to (cleared on arrival)
    TQuaternion m_qUnk310; // 0x310: a rotation read from the transform (Unk7F084654)
    TQuaternion m_qUnk320; // 0x320: the same, read first
    TFLOAT m_fUnk330; // 0x330
    TFLOAT m_fUnk334; // 0x334
    TPString8 m_strUnk338; // 0x338
    TUnk7F022F6C *m_pAnimation33C; // 0x33C
    TINT m_iUnk340; // 0x340, "AnimationOnTouch"
    TINT m_iUnk344; // 0x344, "AnimationOnTrigger"
    TINT m_iUnk348; // 0x348: the material (Unk7F167048); picks the explosion effect
    TINT m_aiBones34C[4]; // 0x34C..0x35B: the explosion bone indices (-1: the prop's position)
    TINT m_iUnk35C; // 0x35C: the number of explosions
    TINT m_iUnk360; // 0x360
    TUINT8 m_aUnk364[0xC]; // 0x364..0x36F
};


inline void APropInteractable::Unk91(TUnk7F16810C a_eOn) { m_oFlags1D0.SetFlag(0x80, a_eOn); }
inline void APropInteractable::Unk92(TUnk7F16810C a_eOn) { m_oFlags1D0.SetFlag(0x100, a_eOn); }
inline void APropInteractable::Unk95(TUnk7F16810C a_eOn) { m_oFlags1D0.SetFlag(0x40, a_eOn); }

inline void APropInteractable::Unk87()
{
    TUnk7F16810C eOn = TUnk7F16810C_0;
    m_oFlags1D0.SetFlag(0x04000000, eOn);
    m_pUnk184 = TNULL;
}

#endif

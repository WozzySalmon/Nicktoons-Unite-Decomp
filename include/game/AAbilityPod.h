#ifndef GAME_AABILITYPOD_H
#define GAME_AABILITYPOD_H

#include "game/AAnimatableObject.h"
#include "game/AWorldPropAnimated.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F1E1E94.h"
#include "game/TUnk7F1E6E18.h"
#include "game/TUnk7F1F6E64.h"
#include "toshi/TSortedArray.h"
#include "toshi/T2Locale.h"

class APlayerEntity;
class TPString8;
class TPooledString8;
class TPString8Static;
class TUnk7F069E78;

// A hint shown when a player gets an ability: the ability id and its
// localised text. The pod keeps them sorted by id. The copy constructor
// keeps the constructor's temporaries in one shared stack slot, and the
// member-wise assignment copies the two words one at a time (as the
// original's insert loops do).
struct AAbilityPodHint {
    AAbilityPodHint() {}
    AAbilityPodHint(TINT a_iAbility) : m_iAbility(a_iAbility) {}
    AAbilityPodHint(TINT a_iAbility, TWCHAR *a_wszText) : m_iAbility(a_iAbility), m_wszText(a_wszText) {}
    AAbilityPodHint(const AAbilityPodHint &a_rcOther) : m_iAbility(a_rcOther.m_iAbility), m_wszText(a_rcOther.m_wszText) {}
    AAbilityPodHint &operator=(const AAbilityPodHint &a_rcOther)
    {
        m_iAbility = a_rcOther.m_iAbility;
        m_wszText = a_rcOther.m_wszText;
        return *this;
    }
    ~AAbilityPodHint() {}

    TINT m_iAbility;   // 0x0
    TWCHAR *m_wszText; // 0x4
};

// Orders the hints by their ability ids.
struct AAbilityPodHintSort {
    TINT operator()(const AAbilityPodHint &a_rcA, const AAbilityPodHint &a_rcB) const
    {
        return a_rcA.m_iAbility - a_rcB.m_iAbility;
    }
};

class TUnk7F023748;

// A 0x290-byte animated world prop that turns an ability pickup into a
// character-specific effect (ring, volume light or tube), then gives the
// nearest matching player the ability and its hint. Its unit is
// src/game/AAbilityPod.cpp. The names of the inherited virtual functions are
// the ones in AWorldPropAnimated/ANTWorldEntity; everything else is named
// after its address.
class AAbilityPod : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    AAbilityPod();
    virtual ~AAbilityPod();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime);       // slot 11
    virtual void Unk7F083C50();                          // slot 22
    // slot 35 (the original vtable has it there, not in slot 23)
    virtual void Unk7F084654();
    virtual TVector4 Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pMotor); // slot 31
    virtual void Unk7F084650(void *a_pUnk, TINT a_iId, TVector4 *a_pOut);        // slot 33
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties);                            // slot 34
    virtual TBOOL Unk7F08469C();                         // slot 48
    virtual TINT Unk7F0846CC();                          // slot 54
    virtual TFLOAT Unk7F08479C();                        // slot 69

    void Unk7F11ED24();

    // Adds the hint text a_iString for ability a_iAbility. The constructor
    // calls it twelve times: each id is loaded before the GetString call and
    // kept in a saved register, which an inline call's argument gives (a
    // constant written straight into the hint is loaded after the call).
    void AddHint(TINT a_iAbility, TINT a_iString)
    {
        m_oHints.Push(AAbilityPodHint(a_iAbility, T2Locale::ms_pSingleton->GetString(a_iString)));
    }

    void Unk7F11EE58();
    void Unk7F11FAC4(TPString8 *a_pName, AAnimatableObject *a_pAnim, TINT a_iUnk);
    AModelInstance *Unk7F11FCE4(TPString8 *a_pName);
    AAnimatableObject *Unk7F11FC60(TPString8 *a_pName);
    void Unk7F11FD24(TINT a_iState);
    void Unk7F11FFF4();
    void Unk7F1201BC(TUnk7F069E78 *a_pProperties);
    TBOOL Unk7F120FA8();
    TBOOL Unk7F120FF0();
    TINT Unk7F121038();
    TBOOL Unk7F121040();

    TINT m_iUnk170;                  // 0x170: the pickup's state (0, 1 or 2)
    TINT m_iUnk174;                  // 0x174: the ability id from "Ability"
    TSortedArray<AAbilityPodHint, AAbilityPodHintSort> m_oHints; // 0x178
    TINT m_iUnk188;                  // 0x188: the pickup's activation state
    TFLOAT m_fUnk18C;                // 0x18C
    TINT m_iUnk190;                  // 0x190: the ability group
    APlayerEntity *m_pPlayer194;     // 0x194
    TFLOAT m_fUnk198;                // 0x198
    TINT m_iUnk19C;                  // 0x19C
    TVector4 m_vUnk1A0;              // 0x1A0
    TINT m_iUnk1B0;                  // 0x1B0
    TINT m_iUnk1B4;                  // 0x1B4
    TINT m_iUnk1B8;                  // 0x1B8: the "HintID" index
    AAnimatableObject *m_pAnim1BC;   // 0x1BC
    AModelInstance *m_pModel1C0;     // 0x1C0
    AModelInstance *m_pModel1C4;     // 0x1C4
    AModelInstance *m_pModel1C8;     // 0x1C8
    TUINT8 m_aUnk1CC[4];             // 0x1CC..0x1CF
    TUnk7F1E1E94 m_oUnk1D0;          // 0x1D0..0x1F7
    TUINT8 m_aPad1F8[8];             // 0x1F8..0x1FF
    TUnk7F1E6E18 m_oUnk200;          // 0x200..0x257
    TUINT8 m_aPad254[0xC];           // 0x254..0x25F
    TPString8 m_pStr260;             // 0x260
    TPString8 m_pStr264;             // 0x264
    TUnk7F1F6E64 m_oUnk268;          // 0x268..0x27B
    TUnk7F1F6E64 m_oUnk27C;          // 0x27C..0x28F

    // The original's .rodata has these unused strings after "bad_alloc",
    // from inline members the linker stripped.
    const TCHAR *UnkStrippedError() TSTRIPPED;
    const TCHAR *UnkStrippedHAL1() TSTRIPPED;
    const TCHAR *UnkStrippedHAL2() TSTRIPPED;
};

inline const TCHAR *AAbilityPod::UnkStrippedError()
{
    return "[ERROR] %s is to long, needs to be less then %d characters\n";
}
inline const TCHAR *AAbilityPod::UnkStrippedHAL1() { return "TTextureFactoryHAL"; }
inline const TCHAR *AAbilityPod::UnkStrippedHAL2() { return "TTextureResourceHAL"; }

inline TINT AAbilityPod::Unk7F0846CC() { return 1; }
inline TFLOAT AAbilityPod::Unk7F08479C() { return (m_iUnk188 != 0) ? -1.4f : -0.4f; }

#endif

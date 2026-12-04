#ifndef GAME_ANTWORLDENTITYANIMATED_H
#define GAME_ANTWORLDENTITYANIMATED_H

#include "game/ANTWorldEntity.h"
#include "toshi/TEvent.h"

class TPString8;
class AAnimatableObject;

// A world entity with an animated model (0x150 bytes). Its unit,
// game/Unk7F0848B4.cpp, is not decompiled yet. The actors (AActorCarl...)
// and ANTCharEntity derive from it. Its main vtable is lbl_80055178: the
// slots below are the ones whose function differs from ANTWorldEntity's
// (slot numbers as in ANTWorldEntity.h; tools/vtdiff.py
// lists them), then its nine new slots, 72-80. Each override keeps the
// name of the slot in ANTWorldEntity.h and gets the original's function.
class ANTWorldEntityAnimated : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ANTWorldEntityAnimated() __asm__("fn_7F084BA4");
    ANTWorldEntityAnimated(const TPString8 &a_rName) __asm__("fn_7F08494C");
    virtual ~ANTWorldEntityAnimated(); // slot 1

    // Model callback installed by AActor: r3 is the entity, which is passed
    // on to fn_7F084EF4 (the unit of this class holds both functions).
    static TBOOL Unk7F084F6C(void *a_pCaller, void *a_pOwner, void *a_pData)
        __asm__("fn_7F084F6C");

    virtual void Unk5(TINT a_iUnk, void *a_pUnk) __asm__("fn_7F085A78");   // slot 5
    virtual TBOOL Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3) __asm__("fn_7F0859C4"); // slot 6
    virtual TBOOL Unk7(TINT a_iMode, void *a_pInstance, TFLOAT a_fUnk) __asm__("fn_7F085E9C"); // slot 7
    virtual void Unk7F23A160() __asm__("fn_7F08621C");              // slot 10
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F084E84");              // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform) __asm__("fn_7F084F8C"); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F085078");              // slot 14
    virtual TINT Unk7F084614() __asm__("fn_7F084EA4");              // slot 17
    // Passes its argument on to the object at 0xD0 (fn_7F021188).
    virtual void Unk7F08461C(TINT a_iUnk) __asm__("fn_7F084EC8");   // slot 18
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount) __asm__("fn_7F08568C"); // slot 20
    virtual void Unk7F083C50() __asm__("fn_7F08693C");              // slot 22
    virtual void Unk7F084620(TFLOAT a_fUnk) __asm__("fn_7F086870"); // slot 23
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F085248");              // slot 34
    virtual void Unk7F084654() __asm__("fn_7F08565C");              // slot 35
    virtual void Unk7F084708() __asm__("fn_7F086504");              // slot 55

    virtual void Unk7F086BE0(AAnimatableObject *a_pAnim = TNULL) __asm__("fn_7F086BE0"); // slot 72
    virtual void Unk7F085164(const TVector4 &a_rcDirection) __asm__("fn_7F085164"); // slot 73: a direction vector (ACrocker passes a temporary)
    virtual void Unk7F0860B8() __asm__("fn_7F0860B8"); // slot 74
    virtual void Unk7F086A10() __asm__("fn_7F086A10"); // slot 75
    virtual TBOOL Unk7F085EEC(void *a_pUnk) __asm__("fn_7F085EEC"); // slot 76
    virtual void Unk7F086BE8() __asm__("fn_7F086BE8"); // slot 77
    virtual void Unk7F086538() __asm__("fn_7F086538"); // slot 78
    virtual void Unk7F0867E8() __asm__("fn_7F0867E8"); // slot 79
    virtual TBOOL Unk7F086264() __asm__("fn_7F086264"); // slot 80

    // Split out of the 0xD0 pad for AActorPatrick: its slot 86 calls
    // fn_7F020D04 and fn_7F020E64 on the object at 0xD0.
    AAnimatableObject *m_pAnimD0;   // 0xD0
    TGenericListener m_oListenerD4; // 0xD4..0xE7: the model's animation events
    class TUnk7F022F6C *m_pUnkE8;   // 0xE8: the animation AWorldPropAnimated::Unk7F13DC64 plays
    TPString8 m_strUnkEC;           // 0xEC: APropGeneratorMain passes it to PlayAnimation
    TUINT8 m_aUnkF0[0x118 - 0xF0];  // 0xF0..0x117
    TUINT8 m_ucUnk118;              // 0x118: APropShakable clears bit 6 on its spawned entity
    TUINT8 m_aUnk119[0x11C - 0x119]; // 0x119..0x11B
    TINT m_iUnk11C;          // 0x11C: APropWater checks it before taking a player
    TUINT8 m_aUnk120[0x148 - 0x120]; // 0x120..0x147
    TFLOAT m_fUnk148;               // 0x148 (0x158 in AEnemy)
    TFLOAT m_fUnk14C;               // 0x14C (0x15C in AEnemy)
};

#endif

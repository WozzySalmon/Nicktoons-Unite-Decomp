#ifndef GAME_APLAYERBEHAVIOUR_H
#define GAME_APLAYERBEHAVIOUR_H

#include "game/AAIBehaviour.h"
#include "game/ANTCharEntity.h"

// The base of the player behaviours (0x1110 bytes), still an un-decompiled
// unit (game/Unk7F0AFAF8.cpp). Its vtable is lbl_8005B150; the declarations
// below are the slots that differ from AAIBehaviour (tools/vtdecl.py). Only
// the members this unit reads are named.
class APlayerBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    APlayerBehaviour() __asm__("fn_7F0AFC6C");
    TINT Unk7F0AFDF0() __asm__("fn_7F0AFDF0");
    TBOOL Unk7F0B10E8(TINT a_iUnk) __asm__("fn_7F0B10E8");
    virtual ~APlayerBehaviour();

    virtual void SetUnk10(TINT a_iUnk) __asm__("fn_7F0B1FA8"); // slot 4
    virtual void Unk8() __asm__("fn_7F0B1F48"); // slot 8
    virtual void Unk9(TFLOAT a_fDeltaTime) __asm__("fn_7F0AFFE4"); // slot 9
    virtual void Unk7F1B9C00(TINT a_iUnk) __asm__("fn_7F0AFDA0"); // slot 11
    virtual void Unk7F1B7740(TINT a_iUnk, void *a_pUnk) __asm__("fn_7F0AFDBC"); // slot 12
    virtual void Unk7F1B7760() __asm__("fn_7F0AFFA8"); // slot 14
    virtual void Unk7F1B79E8() __asm__("fn_7F0B1D4C"); // slot 20
    virtual TINT Unk7F1B833C(ANTCharEntity *a_pEntity) __asm__("fn_7F0B0434"); // slot 27
    virtual TFLOAT Unk7F1B9C14() __asm__("fn_7F0B0F68"); // slot 29
    // fn_7F0B0554 tests r4/r5 and returns TBOOL, as AAIBehaviour's slot 33
    // does in ADoodleBobBehaviour.
    virtual TBOOL Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F0B0554"); // slot 33
    virtual void Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk) __asm__("fn_7F0B06C4"); // slot 35
    virtual void Unk7F1B8028() __asm__("fn_7F0B0060"); // slot 36
    virtual void Unk7F1B9C64(TUnk7F0AEBDCNode *a_pTarget) __asm__("fn_7F0B0CE4"); // slot 40
    virtual TUnk7F0AEBDCNode *Unk7F1B9C6C() __asm__("fn_7F0B0D50"); // slot 41
    virtual TINT Unk7F1B91EC(ANTCharEntity *a_pEntity) __asm__("fn_7F0B0284"); // slot 42
    virtual TFLOAT Unk7F1B9C38() __asm__("fn_7F0AFB60"); // slot 43
    virtual TFLOAT Unk7F1B9C44() __asm__("fn_7F0B0E18"); // slot 44
    virtual TFLOAT Unk7F1B9C50() __asm__("fn_7F0B1E7C"); // slot 45
    virtual void Unk7F0B0E4C() __asm__("fn_7F0B0E4C"); // slot 47
    virtual void Unk7F0B0F9C() __asm__("fn_7F0B0F9C"); // slot 48
    virtual void Unk7F0B10DC() __asm__("fn_7F0B10DC"); // slot 49

    TUINT8 m_aUnkE0[0x30];  // 0xE0..0x10F
    TVector4 m_vUnk110;     // 0x110: queried by APlayerSchedule's slot 16
    TUINT8 m_aUnk120[0xFF0]; // 0x120..0x110F
};

#endif

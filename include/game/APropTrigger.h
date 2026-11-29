#ifndef GAME_APROPTRIGGER_H
#define GAME_APROPTRIGGER_H

#include "game/ANTWorldEntity.h"
#include "game/TUnk7F13ED24.h"


// Placeholder for APropTrigger: only what APropTriggerReverb's code and the
// three vtables APropTrigger stores show. Its own unit is not decompiled yet.
// vtdiff.py compares its main vtable (lbl_800824B8, 72 slots) with
// ANTWorldEntity's (lbl_80054DD8, 71 slots): seven overrides and one new
// slot, so the shared class here is ANTWorldEntity (0xD0 bytes).
//
// Its later base is the shared TUnk7F13ED24 at 0xD0 (vtable pointer at 0xD4,
// this-delta -0xD0): APropTrigger's constructor calls its constructor
// fn_7F13ED24. Its slot 2 has ANTWorldEntity's slot-34 name, so the one
// override below fills both tables.
class APropTrigger : public ANTWorldEntity, public TUnk7F13ED24 {
public:
    static TClass ms_oClass;

    APropTrigger() __asm__("fn_7F153A10");
    virtual ~APropTrigger(); // fn_7F153AD4, now _._12APropTrigger

    // tools/vtdecl.py lbl_800824B8 lbl_80054DD8 include/game/ANTWorldEntity.h:
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F153F18"); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform) __asm__("fn_7F153BA0"); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F153C9C"); // slot 14
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk) __asm__("fn_7F153F38"); // slot 32
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F153DFC"); // slot 34 and TUnk7F13ED24 slot 2
    virtual void Unk7F082B04(const TVector4 &a_rcColour) __asm__("fn_7F153D98"); // slot 66
    // fn_7F153FCC returns 0/1; APropTriggerEndLevel's slot 32 tests it.
    // a_rObject is the object that touched the trigger (slot 32's): the
    // base checks its class (fn_7F153FCC reads its vtable at 0x0).
    virtual TBOOL Unk7F153FCC(TObject &a_rObject) __asm__("fn_7F153FCC"); // slot 72

    TUINT8 m_aUnkD8[0x8]; // 0xD8..0xDF
    TINT m_iUnkE0;        // 0xE0: trigger's "already fired" flag
    TUINT8 m_aUnkE4[0x1C]; // 0xE4..0xFF: the original class is 0x100 bytes
};

#endif

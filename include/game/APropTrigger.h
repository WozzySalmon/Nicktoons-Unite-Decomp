#ifndef GAME_APROPTRIGGER_H
#define GAME_APROPTRIGGER_H

#include "game/ANTWorldEntity.h"
#include "game/TUnk7F13ED24.h"
#include "game/TUnk7F153840Vector.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"

class TUnk7F069E78;

// A trigger volume for a group of classes (read from the "CanTrigger"
// property). vtdiff.py compares its main vtable (lbl_800824B8, 72 slots) with
// ANTWorldEntity's (lbl_80054DD8, 71 slots): seven overrides and one new
// slot, so the shared class here is ANTWorldEntity (0xD0 bytes).
//
// Its later base is TUnk7F13ED24 at 0xD0 (vtable pointer at 0xD4, this-delta
// -0xD0); its slot 2 shares the name of ANTWorldEntity's slot 34. The
// TObject subobject at 0x18 has its own vtable (lbl_80082708). Its 0x18-byte
// vector at 0xE8 holds the classes; the template copies live before this unit.
class APropTrigger : public ANTWorldEntity, public TUnk7F13ED24 {
    TDECLARE_CLASS();

public:
    APropTrigger();
    virtual ~APropTrigger(); // fn_7F153AD4

    // tools/vtdecl.py lbl_800824B8 lbl_80054DD8 include/game/ANTWorldEntity.h:
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties); // slot 34 and TUnk7F13ED24 slot 2
    virtual void Unk7F082B04(const TVector4 &a_rcColour); // slot 66
    // fn_7F153FCC returns 0/1; APropTriggerEndLevel's slot 32 tests it.
    // a_rObject is the object that touched the trigger.
    virtual TBOOL Unk7F153FCC(TObject &a_rObject); // slot 72

    // Stand-in for an inline member removed by the linker: its -1.0f stays
    // in the original's .rodata (the function itself is TSTRIPPED).
    static TFLOAT UnkStrippedMinusOne() TSTRIPPED;

    TUINT8 m_aUnkD8[0x8]; // 0xD8..0xDF
    TINT m_iUnkE0;        // 0xE0: 1 once a trigger has fired
    TBOOL m_bTriggerOnce; // 0xE4, "TriggerOnce"
    TUnk7F153840Vector m_oClasses; // 0xE8..0xFF
};

#endif

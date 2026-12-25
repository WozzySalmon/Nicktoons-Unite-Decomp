#ifndef GAME_APROPTRIGGER_H
#define GAME_APROPTRIGGER_H

#include "game/ANTWorldEntity.h"
#include "game/ATriggerUtil.h"
#include "game/TClassVector.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"

class TPString8;
class AEntityParams;

// A trigger volume for a group of classes (read from the "CanTrigger"
// property). vtdiff.py compares its main vtable (_vt.12APropTrigger, 72 slots) with
// ANTWorldEntity's (_vt.14ANTWorldEntity, 71 slots): seven overrides and one new
// slot, so the shared class here is ANTWorldEntity (0xD0 bytes).
//
// Its later base is ATriggerUtil at 0xD0 (vtable pointer at 0xD4, this-delta
// -0xD0); its slot 2 shares the name of ANTWorldEntity's slot 34. The
// TObject subobject at 0x18 has its own vtable (_vt.12APropTrigger.7TObject). Its 0x18-byte
// vector at 0xE8 holds the classes; the template copies live before this unit.
class APropTrigger : public ANTWorldEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    APropTrigger();
    virtual ~APropTrigger();

    // tools/vtdecl.py _vt.12APropTrigger _vt.14ANTWorldEntity include/game/ANTWorldEntity.h:
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66
    // APropTrigger::AcceptsObject returns 0/1; APropTriggerEndLevel's slot 32 tests it.
    // a_rObject is the object that touched the trigger.
    virtual TBOOL AcceptsObject(TObject &a_rObject); // slot 72

    // Stand-in for an inline member removed by the linker: its -1.0f stays
    // in the original's .rodata (the function itself is TSTRIPPED).
    static TFLOAT UnkStrippedMinusOne() TSTRIPPED;

    TUINT8 m_aUnkD8[0x8]; // 0xD8..0xDF
    TINT m_iHasFired;        // 0xE0: 1 once a trigger has fired
    TBOOL m_bTriggerOnce; // 0xE4, "TriggerOnce"
    TClassVector m_oClasses; // 0xE8..0xFF
};

#endif

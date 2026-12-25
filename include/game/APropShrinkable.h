#ifndef GAME_APROPSHRINKABLE_H
#define GAME_APROPSHRINKABLE_H

#include "game/AWorldPropStatic.h"
#include "game/AStaticMesh.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TVector4.h"

// 0x190 bytes. APropShrinkable's TClass parent is AWorldPropStatic, whose
// shared header already has the 0x110-byte base with ATriggerUtil at +0x100.
// The overrides are the slots tools/vtdecl.py prints for _vt.15APropShrinkable against
// _vt.16AWorldPropStatic, plus the new slot 72. The code is in
// src/game/APropShrinkable.cpp.
class APropShrinkable : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropShrinkable();
    virtual ~APropShrinkable();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual TINT CanBeShrunk() { return 1; } // slot 40
    virtual bool IsResizing() { return m_iShrinkState == 1; } // slot 41
    virtual TINT IsResized() { return m_iShrinkState == 3; } // slot 42
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66
    virtual void SetShrinkForever(TINT a_iShrinkForever) { m_iShrinkForever = a_iShrinkForever; } // slot 72: stores at +0x180

    // Called by slot 11 to test whether there is room to shrink.
    TBOOL HasRoomToGrow();

    // The four words of the vector the shrinking scales towards, written by
    // this unit's static initialiser from lbl_80089AE8.
    static TVector4 ms_vUnk;

    // Stand-in for the stripped inline function whose empty string is in the
    // original's .rodata right after "bad_alloc".
    const TCHAR *UnkStripped() TSTRIPPED;

    AStaticMesh m_oPropMesh;      // 0x110
    ACollisionObject *m_pFilter;     // 0x140
    ACollisionObject *m_pFullSizeCollision;     // 0x144: the entity's original filter
    TUINT8 m_aUnk148[0x8];       // 0x148..0x14F
    TVector4 m_vFullHalfSize;          // 0x150
    TINT m_iShrinkState;              // 0x160: the state read by slot 11
    TFLOAT m_fShrinkTimeLeft;            // 0x164: time left before shrinking again
    TFLOAT m_fShrinkTime;            // 0x168: "ShrinkTime"
    TUINT8 m_aUnk16C[0x4];       // 0x16C..0x16F
    TVector4 m_vShrinkScale;          // 0x170: "ShrinkScale"
    TINT m_iShrinkForever;              // 0x180: set when ShrinkTime is 0
    TFLOAT m_fShrinkAnimationTime;            // 0x184: animation time
    TUINT8 m_aUnk188[0x8];       // 0x188..0x18F
};

// 0x1A0 bytes. It overrides three inherited vtables: the 73-slot one at
// +0x14 (slots 1 and 11), ATriggerUtil's at +0x104 (slot 2, the same function
// as slot 34) and TObject's at +0x18 (GetClass and the destructor).
class APropShrinkableWithTrigger : public APropShrinkable {
    TDECLARE_CLASS();

public:
    APropShrinkableWithTrigger();
    virtual ~APropShrinkableWithTrigger();
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2

    TINT m_iTriggered;        // 0x190: set the first time the slot is used
    TUINT8 m_aUnk194[0xC]; // 0x194
};

#endif

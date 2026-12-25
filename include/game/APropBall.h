#ifndef GAME_APROPBALL_H
#define GAME_APROPBALL_H

#include "game/APropPickupable.h"
#include "game/AModelInstance.h"
#include "toshi/TRef.h"

class TPString8;

// A pickup ball (0x270 bytes). Its unit is game/APropBall.cpp. The
// overrides are the ones in _vt.9APropBall that differ from APropPickupable's
// vtable (tools/vtdiff.py); the destructor is also in the other two vtables.
class APropBall : public APropPickupable {
    TDECLARE_CLASS();

public:
    APropBall();
    virtual ~APropBall(); // slot 1, after the static initialiser in the source

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetVisible(TINT a_iVisible); // slot 18
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual TBOOL CanBePickedUpBy(ANTWorldEntity *a_pOther); // slot 49: inline, emitted after the static initialiser

    TFLOAT UnkStripped() TSTRIPPED;

    void CreateCollision();
    void CreateModel(TPString8 &a_rName);

    TUINT8 m_aPad250[0x4]; // 0x250..0x253: keeps the members below 8-aligned
    TINT m_iUnk254; // 0x254
    TRef<AModelInstance> m_oRef258; // 0x258
    TRef<AModelInstance> m_oRef25C; // 0x25C
    TRef<AModelInstance> m_aRefs260[2]; // 0x260
    TUINT8 m_aUnk268[0x270 - 0x268]; // 0x268..0x26F
};

#endif

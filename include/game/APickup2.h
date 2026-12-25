#ifndef GAME_APICKUP2_H
#define GAME_APICKUP2_H

#include "game/AWorldPropStatic.h"

class TPString8;
class TString8;

// The base of the pickups (0x180 bytes; APickupSolid and APickupSphere derive
// from it). Its code is in src/game/APickup2.cpp; its constructor is at
// 0x7F14218C and its destructor at 0x7F14233C. Its main vtable
// is _vt.8APickup2: the slots below are the ones whose function differs from
// AWorldPropStatic's (tools/vtdecl.py wrote them), then its new slots, 72-79
// (73 is pure). _vt.8APickup2.12ATriggerUtil is its table for ATriggerUtil.
class APickup2 : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    // a_iUnk160 is stored at 0x160 and a_fUnk110 at 0x110; a_rName is passed
    // on, and a_iUnk is tested against 0 (APickupSolid passes 0). The default
    // constructor is inline: APickupSolid's create functions call only
    // AWorldPropStatic::AWorldPropStatic and then set the derived vtables.
    // TSTRIPPED: a unit that includes this header must not emit an
    // out-of-line copy of the inline default constructor.
    APickup2() TSTRIPPED;
    APickup2(TINT a_iMessage, const TString8 &a_rName, TINT a_iUnk, TFLOAT a_fHeightOffset);
    virtual ~APickup2(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66

    virtual void OnCollected(); // slot 72
    virtual TINT GetAmount() = 0; // slot 73: pure; APickupHealth returns 10
        virtual void Throw(class ANTWorldEntity *a_pThrower, const TVector4 &a_rOffset); // slot 74: reads r4/r5
    virtual void EndTrail(); // slot 75
    virtual void SetRespawn(TFLOAT a_fValue); // slot 76: writes f1
    virtual void Activate(); // slot 77
    virtual void Deactivate(); // slot 78
    virtual void SetPickupFrozen(TINT a_iFrozen); // slot 79: every override reads r4

    TFLOAT m_fHeightOffset;                // 0x110: read as a float by APickupSphere
    TUINT8 m_aUnk114[0xC];           // 0x114..0x11F
    TVector4 m_vVelocity;              // 0x120: its Magnitude is scaled by APickupSolid
    TINT m_iPickupState;                  // 0x130
    TINT m_iUnk134;                  // 0x134
    TUINT8 m_aUnk138[0x8];           // 0x138..0x13F
    TVector4 m_vStartPosition;              // 0x140
    TFLOAT m_fRespawnTime;                // 0x150
    TFLOAT m_fRespawn;                // 0x154
    TINT m_iFrozen;                  // 0x158: checked by APickupSolid's slot-11 override
    TUINT32 m_uiCue;              // 0x15C: set to 4 by APickupHealth
    TINT m_iMessage;                  // 0x160
    class APlayerEntity *m_pCollector;  // 0x164
    TFLOAT m_fSpeed;                // 0x168
    TINT m_iCharacter;                  // 0x16C
    class ANTWorldEntity *m_pThrower;   // 0x170
    TUINT8 m_aUnk174[0x180 - 0x174]; // 0x174..0x17F

    // An unused member function the original linker removed; its -1.0f is
    // left at 0x8007C140.
    TFLOAT UnkStripped() TSTRIPPED;

    void CollectByPlayer();
    void UpdateFall(TFLOAT a_fDeltaTime);
    void SetPickupCue(TINT a_iPickupCue);
};

inline APickup2::APickup2() {}
inline void APickup2::EndTrail() {}
inline void APickup2::SetRespawn(TFLOAT a_fValue) { m_fRespawn = a_fValue; }

#endif

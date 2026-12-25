#ifndef GAME_APROPTRAVELATOR_H
#define GAME_APROPTRAVELATOR_H

#include "game/APropTrigger.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"

// One entry of the travelator's path: the entity standing on it, its time on
// the travelator, an offset and the seven floats the "Direction" property
// gives each entry. The class is not in the Toshi decomps; its size comes from
// the vector's 0x40-byte stride and the fields from the code that copies it.
class TPString8;
class ATravelatorEntry {
public:
    ATravelatorEntry() {}
    // Six separate clears, not a loop: the original stores each in turn.
    ATravelatorEntry(ANTWorldEntity *a_pEntity) : m_pEntity(a_pEntity)
    {
        m_afOldSpeeds[0] = 0.0f;
        m_vMoved = TVector4::VEC_ZERO;
        m_afOldSpeeds[1] = 0.0f;
        m_afOldSpeeds[2] = 0.0f;
        m_afOldSpeeds[3] = 0.0f;
        m_afOldSpeeds[4] = 0.0f;
        m_afOldSpeeds[5] = 0.0f;
        m_afOldSpeeds[6] = 0.0f;
        m_fTime = 0.0f;
    }
    // The vector's PushBack copies these fields only.
    ATravelatorEntry(const ATravelatorEntry &a_rOther)
        : m_pEntity(a_rOther.m_pEntity), m_fTime(a_rOther.m_fTime), m_vMoved(a_rOther.m_vMoved)
    {
        m_afOldSpeeds[0] = a_rOther.m_afOldSpeeds[0];
        m_afOldSpeeds[1] = a_rOther.m_afOldSpeeds[1];
        m_afOldSpeeds[2] = a_rOther.m_afOldSpeeds[2];
        m_afOldSpeeds[3] = a_rOther.m_afOldSpeeds[3];
        m_afOldSpeeds[4] = a_rOther.m_afOldSpeeds[4];
        m_afOldSpeeds[5] = a_rOther.m_afOldSpeeds[5];
        m_afOldSpeeds[6] = a_rOther.m_afOldSpeeds[6];
    }
    TBOOL operator==(const ATravelatorEntry &a_rOther) const
    {
        return m_pEntity == a_rOther.m_pEntity;
    }

    ANTWorldEntity *m_pEntity; // 0x00
    TFLOAT m_fTime;           // 0x04: time spent on the travelator
    TUINT8 m_aUnk08[8];        // 0x08..0x0F
    TVector4 m_vMoved;       // 0x10
    TFLOAT m_afOldSpeeds[7];       // 0x20..0x38
    TUINT8 m_aUnk3C[4];        // 0x3C..0x3F
};

// A trigger that carries the entities standing on it along a path read from
// its "Direction" property. "Speed" sets the rate, "TriggerBy" picks one of
// three modes ("alwaysMove", "trigger", "touch") and "CanTrigger" names the
// classes that can be carried. Its size is 0x170 and its TClass version
// 0x10000.
class APropTravelator : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropTravelator();
    virtual ~APropTravelator();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    TINT GetMoveKind(const TCHAR *a_szName) const;
    void MoveEntities(TFLOAT a_fDeltaTime);
    TBOOL IsTouching(ANTWorldEntity *a_pEntity);
    TBOOL IsPathBlocked(ANTWorldEntity *a_pEntity, const TVector4 &a_rUnk);
    TBOOL MovesObject(TObject &a_rObject);

    TVector4 m_vDirection;              // 0x100
    TFLOAT m_fSpeed;                  // 0x110: "Speed"
    TUINT8 m_aUnk114[0xC];             // 0x114..0x11F
    TVector4 m_vVelocity;              // 0x120: direction times speed
    TINT m_iTriggerBy;                    // 0x130: "TriggerBy" mode
    TINT m_iCanTrigger;                    // 0x134: "CanTrigger" mode
    T2DynamicVector<ATravelatorEntry> m_oEntries; // 0x138
    TClassVector m_oClasses;     // 0x150
    TUINT8 m_aUnk168[8];               // 0x168..0x16F
};

#endif

#ifndef GAME_APROPTRAVELATOR_H
#define GAME_APROPTRAVELATOR_H

#include "game/APropTrigger.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"

// One entry of the travelator's path: the entity standing on it, its time on
// the travelator, an offset and the seven floats the "Direction" property
// gives each entry. The class is not in the Toshi decomps; its size comes from
// the vector's 0x40-byte stride and the fields from the code that copies it.
class TUnk7F153668Entry {
public:
    TUnk7F153668Entry() {}
    // Six separate clears, not a loop: the original stores each in turn.
    TUnk7F153668Entry(ANTWorldEntity *a_pEntity) : m_pEntity(a_pEntity)
    {
        m_afUnk20[0] = 0.0f;
        m_vecUnk10 = TVector4::VEC_ZERO;
        m_afUnk20[1] = 0.0f;
        m_afUnk20[2] = 0.0f;
        m_afUnk20[3] = 0.0f;
        m_afUnk20[4] = 0.0f;
        m_afUnk20[5] = 0.0f;
        m_afUnk20[6] = 0.0f;
        m_fUnk04 = 0.0f;
    }
    // The vector's PushBack copies these fields only.
    TUnk7F153668Entry(const TUnk7F153668Entry &a_rOther)
        : m_pEntity(a_rOther.m_pEntity), m_fUnk04(a_rOther.m_fUnk04), m_vecUnk10(a_rOther.m_vecUnk10)
    {
        m_afUnk20[0] = a_rOther.m_afUnk20[0];
        m_afUnk20[1] = a_rOther.m_afUnk20[1];
        m_afUnk20[2] = a_rOther.m_afUnk20[2];
        m_afUnk20[3] = a_rOther.m_afUnk20[3];
        m_afUnk20[4] = a_rOther.m_afUnk20[4];
        m_afUnk20[5] = a_rOther.m_afUnk20[5];
        m_afUnk20[6] = a_rOther.m_afUnk20[6];
    }
    TBOOL operator==(const TUnk7F153668Entry &a_rOther) const
    {
        return m_pEntity == a_rOther.m_pEntity;
    }

    ANTWorldEntity *m_pEntity; // 0x00
    TFLOAT m_fUnk04;           // 0x04: time spent on the travelator
    TUINT8 m_aUnk08[8];        // 0x08..0x0F
    TVector4 m_vecUnk10;       // 0x10
    TFLOAT m_afUnk20[7];       // 0x20..0x38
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

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    TINT Unk7F1528A0(const TCHAR *a_szName) const;
    void Unk7F152DD4(TFLOAT a_fDeltaTime);
    TBOOL Unk7F153140(ANTWorldEntity *a_pEntity);
    TBOOL Unk7F1531BC(ANTWorldEntity *a_pEntity, const TVector4 &a_rUnk);
    TBOOL Unk7F153320(TObject &a_rObject);

    TVector4 m_vecUnk100;              // 0x100
    TFLOAT m_fUnk110;                  // 0x110: "Speed"
    TUINT8 m_aUnk114[0xC];             // 0x114..0x11F
    TVector4 m_vecUnk120;              // 0x120: direction times speed
    TINT m_iUnk130;                    // 0x130: "TriggerBy" mode
    TINT m_iUnk134;                    // 0x134: "CanTrigger" mode
    T2DynamicVector<TUnk7F153668Entry> m_oEntries; // 0x138
    TClassVector m_oClasses;     // 0x150
    TUINT8 m_aUnk168[8];               // 0x168..0x16F
};

#endif

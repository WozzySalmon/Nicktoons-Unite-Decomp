#ifndef GAME_ADOOMSDAYTROOPERSCHEDULE_H
#define GAME_ADOOMSDAYTROOPERSCHEDULE_H

#include "game/AEnemySchedule.h"
#include "game/ANTWorldEntity.h"

// The entity at AAISchedule::m_pUnk0C. Only the members the schedule reads
// are described beyond ANTWorldEntity's 0xD0 bytes.
class ADoomsdayTrooperView : public ANTWorldEntity {
public:
    // A timer and how many times it was restarted (ADoomsdayTrooper's
    // m_fUnk43C/m_iStunCount, seen from 0x10 into the trooper).
    struct ADoomsdayStunTimerView {
        TFLOAT m_fTime; // 0x0
        TINT m_iCount;  // 0x4
        void Clear()
        {
            m_fTime = 0.0f;
            m_iCount = 0;
        }
        // ADoomsdayTrooperBehaviour::OnHitByAttack: the constant inside the
        // inline is loaded after the count's store, as in the original.
        void Restart()
        {
            m_iCount++;
            m_fTime = 1.5f;
        }
    };

    // The two resets of schedule id 0x35 (ADoomsdayTrooper's slot 11 clears
    // the same four fields). The original reads m_pUnk0C once for each.
    void ClearUnk3AC()
    {
        m_iUnk3AC = -1;
        m_iUnk280 = 0;
    }
    void ClearUnk42C() { m_oStunTimer.Clear(); }

    TUINT8 m_aUnkD0[0x280 - 0xD0]; // 0xD0..0x27F
    TINT m_iUnk280;                // 0x280
    TUINT8 m_aUnk284[0x3AC - 0x284]; // 0x284..0x3AB
    TINT m_iUnk3AC;                // 0x3AC
    TUINT8 m_aUnk3B0[0x42C - 0x3B0]; // 0x3B0..0x42B
    ADoomsdayStunTimerView m_oStunTimer;             // 0x42C
    TUINT8 m_aUnk434[0x440 - 0x434]; // 0x434..0x43F
    TINT m_iStunCount;                // 0x440
};

// The Doomsday trooper's enemy schedule (0x58 bytes, no data of its own).
// InitialiseClass registers seven schedules (ids 0x19-0x20) in the table at
// 0x80128438. The code is in src/game/ADoomsdayTrooperSchedule.cpp.
class ADoomsdayTrooperSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    ADoomsdayTrooperSchedule();
    virtual ~ADoomsdayTrooperSchedule(); // slot 3: fn_7F0D30EC, written inline

    virtual void *GetScheduleData(TINT a_iUnk); // slot 11
    virtual void OnTaskFailed(TINT a_iUnk); // slot 14
    virtual void OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL StartTask(TINT a_iUnk); // slot 16
    virtual TFLOAT GetAttackWaitTime(); // slot 19
    virtual void UpdateTask(TINT a_iUnk, TFLOAT a_fUnk); // slot 17



    // Stand-in for a removed inline member whose -1.0f is in this unit's
    // .rodata but is not used by any retained function.
    static TSTRIPPED TFLOAT UnkStrippedNegOne();
};

// The definitions filled by InitialiseClass.
extern AAIScheduleTable<8> g_oDoomsdayTrooperSchedules;

#endif

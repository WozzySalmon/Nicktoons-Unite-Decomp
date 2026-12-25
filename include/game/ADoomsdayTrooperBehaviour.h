#ifndef GAME_ADOOMSDAYTROOPERBEHAVIOUR_H
#define GAME_ADOOMSDAYTROOPERBEHAVIOUR_H

#include "game/ADoomsdayTrooper.h"
#include "game/ADoomsdayTrooperSchedule.h"
#include "game/AEnemyBehaviour.h"
#include "game/ANTWorldEntity.h"
#include "game/ARandom.h"
#include "game/AAIEnemyNode.h"
#include "game/AGameplayData.h"
#include "game/AAIScheduleManager.h"
#include "game/AAITargetRegistry.h"
#include "toshi/T2DList.h"

extern AAITargetRegistry g_oDoomsdayTrooperTargets;

class ADoomsdayTrooperBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    ADoomsdayTrooperBehaviour();
    virtual ~ADoomsdayTrooperBehaviour();

    virtual void SelectSchedule(); // slot 14
    virtual void OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed); // slot 12
    // Stripped from the game; only its -1.0f is left at the end of the
    // unit's float constants.
    static TFLOAT UnkStripped() TSTRIPPED;
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual TBOOL NeedsNewEnemy(); // slot 39
    virtual void SetSelectedEnemy(AAIEnemyNode *a_pTarget); // slot 40
    virtual AAIEnemyNode *ChooseEnemy(); // slot 41
    virtual TBOOL GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iWeapon); // slot 60
    virtual TINT OnHitByAttack(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 63
    virtual TINT OnAttackedByPlayer(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 65
    virtual TBOOL OnHitFromPosition(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 66
    virtual TFLOAT GetSightRange(); // slot 29: inline, emitted after the static initialiser

    // The attack id ChooseAttack picks (8, 9 or 10; slot 14 also tests -1).
    // An enum, not an int: GCC only uses its case-cost table for int switch
    // indexes, and slot 14's case tree is the one built without it.
    enum TUnkAttackId {
        TUnkAttackId_None = -1
    };

    TUnkAttackId ChooseAttack(TFLOAT a_fUnk);

    TINT m_iLastAttack;                 // 0x120: the last chosen attack id
    TUINT8 m_aUnk124[0x130 - 0x124]; // 0x124..0x12F
};

inline TFLOAT ADoomsdayTrooperBehaviour::GetSightRange()
{
    return AGameplayData::ms_pSingleton->m_pSightRanges->m_fDoomsdayTrooper;
}

#endif

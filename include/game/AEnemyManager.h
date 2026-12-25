#ifndef GAME_AENEMYMANAGER_H
#define GAME_AENEMYMANAGER_H

#include "toshi/Defines.h"
#include "toshi/T2DList.h"
#include "toshi/TSingleton.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"
#include "toshi/TPString8.h"

class ASpawnedEnemyView;
class AEnemy;
class ANTWorldEntity;
class TClass;
class TString8;

// An enemy in one of the manager's lists (0x10 bytes, vtable at the end; its
// destructor is AEnemyManagerNode::~AEnemyManagerNode).
class AEnemyManagerNode : public T2DList<AEnemyManagerNode>::Node {
public:
    virtual ~AEnemyManagerNode();

    AEnemy *m_pEnemy; // 0x8
};

// The enemy pool (0x1BC bytes; the object whose pointer is at AEnemyManager::ms_pSingleton;
// code in game/AEnemyManager.cpp): it keeps for each of the 27 enemy types a
// list of enemies that are made and waiting (0x4) and a list of those out in
// the level (0xDC), and reuses the oldest of the second when the first runs
// dry. AFlyThroughState sets m_iAllFrozen to 1 on insertion and 0 on removal.
class AEnemyManager : public TSingleton<AEnemyManager> {
public:
    AEnemyManager();
    virtual ~AEnemyManager();

    // Loads the 9 TRB files the enemies' animations come from, and frees them.
    void LoadEnemyData(TINT a_iUnk);
    void UnloadEnemyData(TINT a_iUnk);
    // Finds the waiting enemy with the entity id a_iId (ANTWorldEntity's word
    // at 4; ASSeqController passes an actor id), or the one named a_rName.
    ANTWorldEntity *FindWaitingEnemy(TINT a_iId);
    ANTWorldEntity *FindWaitingEnemy(const TString8 &a_rName);

    void SetAllFrozen(TINT a_iValue);
    // The per-frame update (Update calls it).
    void Update(TFLOAT a_fDeltaTime);
    void CreateEnemies(TINT a_iKey, TINT a_iCount);
    // Called once for each controller in OnUpdate.
    void RemoveAllOfType(TINT a_iIndex);
    // AEnemyManager::SpawnEnemy reads r3-r10 and two stack arguments (10 total). APropShakable,
    // AProjectileCrockerSpawnGrunt, APhaseSoldier and AEnemyTrigger all call it.
    // The three small values are words in the original (stored with stw).
    ASpawnedEnemyView *SpawnEnemy(TINT a_iType, const TVector4 &a_rVec, const TQuaternion &a_rQuat,
                             TINT a_iUnk30, TINT a_iUnk31, void *a_pUnk40, TINT a_iUnk32,
                             void *a_pUnk38, TINT a_iUnk);
    // An inline form of it with the usual flags as default arguments and no
    // a_pUnk38. AVlad's, AFleabotBoss's and AWalker's summon loops call it: as
    // inline parameters the flags live long enough for the loop pass to
    // move the stack argument 1 out of the loop in its first pass, before
    // the TNULL, as in the original (AEnemyTrigger and AProjectileCrockerSpawnGrunt call
    // SpawnEnemy itself). TSTRIPPED and defined after the class: the
    // class's unit would write out a copy the original doesn't have.
    TSTRIPPED ASpawnedEnemyView *Unk7F0C4380Default(TINT a_iType, const TVector4 &a_rVec,
                                              const TQuaternion &a_rQuat, void *a_pUnk40,
                                              TINT a_iUnk30 = 1, TINT a_iUnk31 = 1,
                                              TINT a_iUnk32 = 1, TINT a_iUnk = 1);

    TINT GetNumWaiting(TINT a_iId);
    void ReturnEnemy(AEnemy *a_pEnemy);
    TINT GetNumOut(TINT a_iId);


    T2DList<AEnemyManagerNode> m_aoWaiting[27]; // 0x04: enemies waiting, for each type
    T2DList<AEnemyManagerNode> m_aoOut[27]; // 0xDC: enemies out in the level
    TINT m_iAllFrozen;                      // 0x1B4
};

inline ASpawnedEnemyView *AEnemyManager::Unk7F0C4380Default(TINT a_iType, const TVector4 &a_rVec,
                                                      const TQuaternion &a_rQuat, void *a_pUnk40,
                                                      TINT a_iUnk30, TINT a_iUnk31, TINT a_iUnk32,
                                                      TINT a_iUnk)
{
    return SpawnEnemy(a_iType, a_rVec, a_rQuat, a_iUnk30, a_iUnk31, a_pUnk40, a_iUnk32, TNULL, a_iUnk);
}

// The enemy type number of a class (defined in game/ASyndicateGrunt.cpp).
TINT GetEnemyType(const TClass *a_pClass);

#endif

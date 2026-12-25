#ifndef GAME_AAITARGETREGISTRY_H
#define GAME_AAITARGETREGISTRY_H

#include "toshi/Defines.h"
#include "toshi/T2DList.h"

class AAIEnemyNode;
class ANTCharEntity;

// A node of AAITargetRegistry's lists (0x14 bytes, TMalloc'd by CreatePool).
class AAITargetRegistryNode : public T2DList<AAITargetRegistryNode>::Node {
public:
    ~AAITargetRegistryNode() {}

    ANTCharEntity *m_pTarget; // 0x8: the key
    TINT m_iCount;           // 0xC: how many times it was added
    TINT m_iAttackState;          // 0x10: the state set by SetAttackState
};

// The 0x10-byte target registry built by AAITargetRegistry::AAITargetRegistry and used by the
// behaviours' slot 40: the entities in use, counted, are in the first list,
// and a pool of eight spare nodes (made by CreatePool) is in the second.
class AAITargetRegistry {
public:
    AAITargetRegistry();
    ~AAITargetRegistry();

    void CreatePool();
    void DestroyPool();
    void AddRef(ANTCharEntity *a_pEntity);
    void RemoveRef(ANTCharEntity *a_pEntity);
    TBOOL IsTaken(ANTCharEntity *a_pEntity);
    TINT GetCount(ANTCharEntity *a_pEntity);
    TINT GetAttackState(ANTCharEntity *a_pEntity);
    void SetAttackState(ANTCharEntity *a_pEntity, TINT a_iState);

    T2DList<AAITargetRegistryNode> m_oUsed;  // 0x0
    T2DList<AAITargetRegistryNode> m_oSpare; // 0x8
};

extern AAITargetRegistry g_oMiniFleabotTargets;
extern AAITargetRegistry g_oSyndicateGruntTargets;

#endif

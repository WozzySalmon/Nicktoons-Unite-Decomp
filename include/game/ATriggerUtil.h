#ifndef GAME_ATRIGGERUTIL_H
#define GAME_ATRIGGERUTIL_H

#include "toshi/T2SList.h"
#include "toshi/TString8.h"

class ANTWorldEntity;
class AEntityParams;

// A target of ATriggerUtil (0x14 bytes): the entity, or the name of the
// entity still to be found. The nodes come from a free list of 0x80 made
// when it is first empty (game/Unk7F13ED24.cpp).
class ATriggerUtilNode : public T2SList<ATriggerUtilNode>::Node {
public:
    ATriggerUtilNode() : m_pUnk4(TNULL), m_strName("") {}

    ANTWorldEntity *m_pUnk4; // 0x4
    TString8 m_strName;      // 0x8
};

// The targets of a trigger (8 bytes, a list at 0 and its vtable pointer at
// 4): the entities a trigger, a door or an enemy passes its events to,
// read from the "Target", "ExtraTargets" and "SpecialTarget" properties.
// AEnemy and the world props have it as a later base. Its vtable is
// lbl_8007A828. The code is in game/Unk7F13ED24.cpp.
class ATriggerUtil {
public:
    typedef T2SList<ATriggerUtilNode> List;

    ATriggerUtil();
    virtual ~ATriggerUtil();                           // slot 1
    // Slot 2 has the name of ANTWorldEntity's slot 34: AEnemy and the props
    // put one function in both slots, so one override covers both. Reads
    // the targets' names.
    virtual void ProcessParams(AEntityParams *a_pProperties) __asm__("fn_7F13EDB8"); // slot 2

    // Returns the name of the target at a_iIndex (empty when there is none).
    TString8 GetTargetName(TINT a_iIndex);
    // Adds a target holding a_pEntity (TFALSE for none).
    TBOOL AddTarget(ANTWorldEntity *a_pEntity);
    // Sets the entity of the target at a_iIndex.
    void SetTargetEntity(ANTWorldEntity *a_pEntity, TINT a_iIndex);
    // Forgets every target.
    void ClearTargets();
    // The entity of the first target (TNULL when there are none).
    ANTWorldEntity *GetFirstTarget();
    // Passes a_pEntity to each target's entity (its slot 43).
    void TriggerAllTargets(ANTWorldEntity *a_pEntity);

    List m_oList; // 0x0
};

#endif

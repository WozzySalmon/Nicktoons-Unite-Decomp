#ifndef GAME_ATELEPORTERHELPER_H
#define GAME_ATELEPORTERHELPER_H

#include "toshi/Defines.h"
#include "game/ANTWorldEntity.h"

class AEntityParams;

// The second argument the helper passes to slot 43 of the target entity in
// ATeleporterHelper::OnTriggered: a word 2, then the destination entity.
struct ATeleportMessage {
    TINT m_iCommand;
    void *m_pDestination;
};

// A world entity that reads the property names "TargetEntity" and
// "DestinationEntity" (ATeleporterHelper::ProcessParams), resolves the two names it was given to
// world entities (ATeleporterHelper::PostCreate) and asks the target entity to use the
// destination (ATeleporterHelper::OnTriggered). Its data ends at 0xD8; the class is 0xE0 bytes,
// aligned to 16. The code is in src/game/ATeleporterHelper.cpp.
class ATeleporterHelper : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ATeleporterHelper();
    virtual ~ATeleporterHelper();

    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    // Stand-in for an inline member the original linker removed: its 0.0f
    // constant is the four zero bytes after "bad_alloc" in this unit's
    // .rodata (as in ADoodleBobBehaviour).
    static TSTRIPPED TFLOAT UnkStripped();

    // 0xD0 and 0xD4: the names read from the "TargetEntity" and
    // "DestinationEntity" properties, replaced (slot 35) by the entities with
    // those names.
    union {
        const TCHAR *m_szTargetEntity;
        ANTWorldEntity *m_pTargetEntity;
    };
    union {
        const TCHAR *m_szDestinationEntity;
        ANTWorldEntity *m_pDestinationEntity;
    };
    TUINT8 m_aUnkD8[8]; // 0xD8: padding to the class size 0xE0
};

#endif

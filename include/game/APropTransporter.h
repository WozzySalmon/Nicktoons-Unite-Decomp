#ifndef GAME_APROPTRANSPORTER_H
#define GAME_APROPTRANSPORTER_H

#include "game/ANTWorldEntity.h"
#include "game/AEntityParams.h"
#include "game/ATriggerUtil.h"

// A world entity (0x100 bytes, alignment 16) that moves the first entity in
// its ATriggerUtil list to a destination point: slot 34 reads the property
// "DestinationPoint", slot 43 resolves its pooled name into that entity and
// calls the local helper MoveEntityTo. vtdiff.py _vt.16APropTransporter.7TObject against
// _vt.14ANTWorldEntity gives the three overrides of slots 1, 34 and 43; the shared
// ATriggerUtil base is at 0xD0 (its vtable pointer at 0xD4).
class APropTransporter : public ANTWorldEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    APropTransporter();
    virtual ~APropTransporter();

    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    static TBOOL MoveEntityTo(ANTWorldEntity *a_pEntity, TVector4 *a_pUnk);

    // Stand-in for a function the original linker removed: its only
    // constant, -1.0f, stayed in .rodata before the vtables.
    TSTRIPPED TFLOAT UnkStripped1();

    TUINT8 m_aUnkD8[8]; // 0xD8..0xDF
    TVector4 m_vDestination; // 0xE0
    TFLOAT m_fUnkF0; // 0xF0
    TUINT8 m_aUnkF4[0xC]; // 0xF4..0xFF
};

#endif

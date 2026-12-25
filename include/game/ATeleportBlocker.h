#ifndef GAME_ATELEPORTBLOCKER_H
#define GAME_ATELEPORTBLOCKER_H

#include "game/ANTWorldEntity.h"

class AEntityParams;

// A world entity (0xE0 bytes, alignment 16) whose two properties control
// teleporting into and out of its box. Slot 34 reads the box from the
// "AABBDimensions" property and builds a collision filter at 0x20; slot 35
// copies the box's two corners into that filter. Its only overrides are
// those two slots and the destructor (vtdiff.py lbl_80095A90 _vt.14ANTWorldEntity).
class ATeleportBlocker : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ATeleportBlocker();
    virtual ~ATeleportBlocker();

    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35

    // Stand-ins for inline members the original linker removed. Their
    // constants are this file's .rodata: 0.0f just after "bad_alloc",
    // -1.0f after the property strings.
    TSTRIPPED TFLOAT UnkStrippedZero();
    TSTRIPPED TFLOAT UnkStrippedNegOne();

    TINT m_iPreventTeleportIntoArea;   // 0xD0, "PreventTeleportIntoArea"
    TINT m_iPreventTeleportOutOfArea;   // 0xD4, "PreventTeleportOutOfArea"
    TUINT8 m_aUnkD8[8]; // 0xD8..0xDF
};

#endif

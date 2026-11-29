#ifndef GAME_TUNK7F11BAB0_H
#define GAME_TUNK7F11BAB0_H

#include "game/ANTWorldEntity.h"

// The entity ACalamitousSchedule's 0xC member points at: an ANTWorldEntity
// (its vtable pointer is at 0x14, as in AGiantClamSchedule) with a pointer to
// another entity at 0x850. The pointer is tested by the 0xAB..0xAF tasks.
class TUnk7F11BAB0 : public ANTWorldEntity {
public:
    // Called with the word before the entity; the code is in ACalamitous's
    // unit and has no mangled name here.
    TBOOL Unk7F118E68() __asm__("fn_7F118E68");

    TUINT8 m_aUnkD0[0x780]; // 0xD0..0x84F
    void *m_pUnk850;        // 0x850
};

#endif

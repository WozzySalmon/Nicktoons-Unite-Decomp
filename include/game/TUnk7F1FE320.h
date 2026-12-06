#ifndef GAME_TUNK7F1FE320_H
#define GAME_TUNK7F1FE320_H

#include "game/TUnk7F1FD720.h"
#include "toshi/Defines.h"
#include "toshi/TSingleton.h"

// A 0x5F8-byte manager of ten small actors, a TSingleton (pointer at
// lbl_80195DA8): the data ends at 0x5F4, where GCC puts the vtable pointer
// for the virtual destructor.
class TUnk7F1FE320 : public TSingleton<TUnk7F1FE320> {
public:
    TUnk7F1FE320();
    virtual ~TUnk7F1FE320();
    TUnk7F1FD720 *Unk7F1FE384(void *a_pPlayer);
    void Unk7F1FE4A4(TFLOAT a_fUnk);
    void Unk7F1FE500();

    // 0x0: the empty TSingleton base still takes 4 bytes
    TUnk7F1FD720 m_aRat[10]; // 0x4..0x5F3
};

#endif

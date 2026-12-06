#ifndef GAME_TUNK7F1F9CB0_H
#define GAME_TUNK7F1F9CB0_H

#include "game/TUnk7F1F8870.h"
#include "toshi/TSingleton.h"

// The game's special-effect manager (0x1214 bytes). It owns 16 effect slots
// at 0x10; the virtual destructor introduced here puts the vptr at 0x1210.
// Its vtable (one destructor slot) belongs to the earlier source file of
// this unit. It is a TSingleton (pointer at lbl_80195D90). All names are addresses: this
// class has no TClass and no name in a Toshi decompilation.
class TUnk7F1F9CB0 : public TSingleton<TUnk7F1F9CB0> {
public:
    TUnk7F1F9CB0();
    virtual ~TUnk7F1F9CB0(); // fn_7F1F9E48

    TUnk7F1F8870 *Unk7F1F9D14(TINT a_iType, void *a_pUnk);
    void Unk7F1F9DA0(TFLOAT a_fDeltaTime);
    void Unk7F1F9DFC();

    // 0x0: the empty TSingleton base still takes 4 bytes
    TUINT8 m_aUnk04[0xC];     // 0x04

    // An inline helper: this unit has the class's vtable, so GCC writes it
    // out of line too, and the original linker dropped that unused copy.
    TUnk7F1F8870 *Slot(TINT a_iIndex) TSTRIPPED;

    TUnk7F1F8870 m_aSlot[16]; // 0x10..0x120F
};

inline TUnk7F1F8870 *TUnk7F1F9CB0::Slot(TINT a_iIndex)
{
    return &m_aSlot[a_iIndex];
}

#endif

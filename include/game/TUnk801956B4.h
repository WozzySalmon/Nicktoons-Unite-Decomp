#ifndef GAME_TUNK801956B4_H
#define GAME_TUNK801956B4_H

#include "game/TUnk7F02F0BCArray.h"
#include "toshi/TSingleton.h"

// A TSingleton manager (pointer at lbl_801956B4; vtable at 0xF0).
class TUnk801956B4 : public TSingleton<TUnk801956B4> {
public:
    TUnk801956B4();
    virtual ~TUnk801956B4();

    // The commands are passed by value (the callers copy them).
    void Unk7F02E498(TUnkCommand a_oCommand, TINT a_iValue);
    TBOOL Unk7F02E58C(TUnkCommand a_oCommand, TINT *a_pOut);
    void Unk7F02E6FC(const TUnkCommand *a_pCommand);
    TBOOL Unk7F02E7E8(TUnkCommand a_oCommand);
    TBOOL Unk7F02E908(const TUnkCommand *a_pCommand);
    TBOOL Unk7F02EA28(const TUnkCommand *a_pCommand, TINT a_i0, TINT a_i1, TINT a_i2);
    void Update(TFLOAT a_fDeltaTime);
    void Unk7F02EB94(TINT a_iUnk);
    void Unk7F02ED38(TINT a_iUnk);
    void Unk7F02F074();
    void Unk7F02F098();

    // 0x000: the empty TSingleton base still takes 4 bytes
    TUnk7F02F0BCArray m_oUnk04; // 0x004
    TUnk7F02F0BCArray m_oUnk78; // 0x078
    TINT m_iUnkEC;              // 0x0EC

};

#endif

#ifndef GAME_TUNK7F20E260_H
#define GAME_TUNK7F20E260_H

#include "game/TUnk7F219FDC.h"
#include "game/ALoadingScreenState.h"

// A picture element (0x124 bytes, constructor fn_7F20E260, code in
// game/Unk7F202744.cpp): a colour and alpha animation (TUnk7F20DA24) that
// passes everything to its picture, a TUnk7F2AE5C0 at 0xB4.
class TUnk7F20E260 : public TUnk7F20DA24 {
public:
    TUnk7F20E260() __asm__("fn_7F20E260");
    virtual ~TUnk7F20E260();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F20E2F4");
    virtual void Render() __asm__("fn_7F20E3FC");
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight) __asm__("fn_7F20E380");
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F20E3A4");
    virtual void Unk11(TUINT32 a_uiColour) __asm__("fn_7F20E434");
    virtual TUINT32 Unk12() __asm__("fn_7F20E460");
    virtual void Unk15(TFLOAT a_fAlpha) __asm__("fn_7F20E468");
    virtual TFLOAT Unk16() __asm__("fn_7F20E48C");

    void Unk7F20E338(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F20E338");
    void Unk7F20E35C(TUnk7F2AECAC *a_pMaterial) __asm__("fn_7F20E35C");

    TUnk7F2AE5C0 m_oPicture; // 0xB4
};

#endif

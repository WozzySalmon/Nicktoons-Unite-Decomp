#ifndef GAME_TUNK7F20E260_H
#define GAME_TUNK7F20E260_H

#include "game/TUnk7F219FDC.h"
#include "game/ALoadingScreenState.h"

// A picture element (0x124 bytes, constructor fn_7F20E260, code in
// game/TUnk7F20E260.cpp): a colour and alpha animation (TUnk7F20DA24) that
// passes everything to its picture, a TUnk7F2AE5C0 at 0xB4.
class TUnk7F20E260 : public TUnk7F20DA24 {
public:
    TUnk7F20E260();
    virtual ~TUnk7F20E260();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual void Unk11(TUINT32 a_uiColour);
    virtual TUINT32 Unk12();
    virtual void Unk15(TFLOAT a_fAlpha);
    virtual TFLOAT Unk16();

    void Unk7F20E338(TFLOAT a_fWidth, TFLOAT a_fHeight);
    void Unk7F20E35C(TUnk7F2AECAC *a_pMaterial);

    TUnk7F2AE5C0 m_oPicture; // 0xB4
};

#endif

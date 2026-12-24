#ifndef GAME_TUNK7F089CDC_H
#define GAME_TUNK7F089CDC_H

#include "game/TUnk7F0882E4.h"

class AModelInstance;

// The 0x50-byte marker the "Unk7F0899C0" player component creates
// (constructor fn_7F089CDC, vtable lbl_80055D70). It shows a "prop_shrink"
// model three times (at 0x30, 0x34 and 0x38, scaled by 1, 0.8 and 0.6) that
// blinks over time (the three floats at 0x3C, 0x40 and 0x44 follow a timer
// at 0x48 that wraps at 1.33).
class TUnk7F089CDC : public TUnk7F0882E4 {
public:
    TUnk7F089CDC() __asm__("fn_7F089CDC");
    virtual ~TUnk7F089CDC();

    virtual void Reset();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateModel();
    virtual void SetUnk18(TINT a_iUnk);

    // fn_7F089DC8: creates the three models.
    void CreateModels() __asm__("fn_7F089DC8");

    AModelInstance *m_pUnk30; // 0x30
    AModelInstance *m_pUnk34; // 0x34
    AModelInstance *m_pUnk38; // 0x38
    TFLOAT m_fUnk3C;          // 0x3C
    TFLOAT m_fUnk40;          // 0x40
    TFLOAT m_fUnk44;          // 0x44
    TFLOAT m_fUnk48;          // 0x48
    TINT m_iUnk4C;            // 0x4C
};

#endif

#ifndef GAME_ASHRINKMARKER_H
#define GAME_ASHRINKMARKER_H

#include "game/ATargetMarker.h"

class AModelInstance;

// The 0x50-byte marker the "Unk7F0899C0" player component creates
// (constructor AShrinkMarker::AShrinkMarker, vtable lbl_80055D70). It shows a "prop_shrink"
// model three times (at 0x30, 0x34 and 0x38, scaled by 1, 0.8 and 0.6) that
// blinks over time (the three floats at 0x3C, 0x40 and 0x44 follow a timer
// at 0x48 that wraps at 1.33).
class AShrinkMarker : public ATargetMarker {
public:
    AShrinkMarker();
    virtual ~AShrinkMarker();

    virtual void Reset();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateModel();
    virtual void SetShown(TINT a_iShown);

    // AShrinkMarker::CreateModels: creates the three models.
    void CreateModels();

    AModelInstance *m_pModel1; // 0x30
    AModelInstance *m_pModel2; // 0x34
    AModelInstance *m_pModel3; // 0x38
    TFLOAT m_fOpacity1;          // 0x3C
    TFLOAT m_fOpacity2;          // 0x40
    TFLOAT m_fOpacity3;          // 0x44
    TFLOAT m_fTime;          // 0x48
    TINT m_iShowModels;            // 0x4C
};

#endif

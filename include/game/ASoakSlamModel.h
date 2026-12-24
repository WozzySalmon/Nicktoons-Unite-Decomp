#ifndef GAME_ASOAKSLAMMODEL_H
#define GAME_ASOAKSLAMMODEL_H

#include "toshi/TRef.h"
#include "game/AModelInstance.h"

class TString8;
class TVector4;

// One model of the soak-slam shockwave (0x28 bytes, no vtable; the effect in
// game/ASoakSlamShockwave.cpp holds four). Over a time line it fades in, stays,
// fades out and is hidden, and its scale goes from a start value to a middle
// value and on to an end value. Address names; the code is in
// src/game/ASoakSlamModel.cpp.
class ASoakSlamModel {
public:
    ASoakSlamModel();
    ~ASoakSlamModel();

    // Looks the model up by name in the model manager and resets it.
    void SetModel(const TString8 &a_rName);
    void SetTimes(TFLOAT a_fStart, TFLOAT a_fFadeInEnd, TFLOAT a_fFadeOutStart, TFLOAT a_fEnd);
    void SetScales(TFLOAT a_fStart, TFLOAT a_fMiddle, TFLOAT a_fEnd);
    void SetAlpha(TFLOAT a_fAlpha);
    // Places the model and sets the overall scale.
    void Start(const TVector4 &a_rPosition, TFLOAT a_fScale);
    void Hide();
    // Shows, fades and scales the model for a time on the line.
    void Update(TFLOAT a_fTime);

    TRef<AModelInstance> m_oModel; // 0x00
    TFLOAT m_fStart;               // 0x04
    TFLOAT m_fFadeInEnd;           // 0x08
    TFLOAT m_fFadeOutStart;        // 0x0C
    TFLOAT m_fEnd;                 // 0x10
    TFLOAT m_fScaleStart;          // 0x14
    TFLOAT m_fScaleMiddle;         // 0x18
    TFLOAT m_fScaleEnd;            // 0x1C
    TFLOAT m_fAlpha;               // 0x20
    TFLOAT m_fScale;               // 0x24

private:
    // The unit's .rodata has an empty string after "bad_alloc" that no code
    // uses (a stripped inline).
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *ASoakSlamModel::UnkStripped() { return ""; }

#endif

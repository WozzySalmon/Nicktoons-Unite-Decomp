#ifndef GAME_APROPCURVEPLATFORM_H
#define GAME_APROPCURVEPLATFORM_H

#include "game/APropPlatform.h"
#include "toshi/TVector4.h"

// A moving platform that walks along a curve through the platform's list of
// positions (0x280 bytes, 16-aligned). Its code is in
// src/game/APropCurvePlatform.cpp. Its main vtable differs from
// APropPlatform's in slots 1, 32, 90 and 91 only.
class APropCurvePlatform : public APropPlatform {
    TDECLARE_CLASS();

public:
    APropCurvePlatform();
    virtual ~APropCurvePlatform(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    // The three curve points are passed by value (slot 11 copies them).
    virtual void Unk90(TVector4 a_vPos1, TVector4 a_vPos2, TVector4 a_vPos3,
                       TFLOAT a_fDeltaTime); // slot 90
    // The three curve points are passed by value (Unk90 copies them).
    virtual TBOOL Unk91(TVector4 a_vPos0, TVector4 a_vPos1, TVector4 a_vPos2,
                        TVector4 &a_rOut, TFLOAT a_fDeltaTime); // slot 91

    TVector4 m_vUnk260;  // 0x260: the current/starting point of the curve
    TINT m_iUnk270;      // 0x270
    TUINT8 m_aUnk274[0xC]; // 0x274..0x27F: tail padding

    // The original's .rodata has an empty string and a render-name warning
    // after "bad_alloc", from inline members the linker stripped.
    const TCHAR *UnkStripped() TSTRIPPED;
    const TCHAR *UnkStrippedError() TSTRIPPED;
};

inline const TCHAR *APropCurvePlatform::UnkStripped() { return ""; }
inline const TCHAR *APropCurvePlatform::UnkStrippedError()
{
    return "[ERROR] %s is to long, needs to be less then %d characters\n";
}

#endif

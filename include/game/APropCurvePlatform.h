#ifndef GAME_APROPCURVEPLATFORM_H
#define GAME_APROPCURVEPLATFORM_H

#include "game/APropPlatform.h"
#include "toshi/TVector4.h"

// A moving platform that walks along a curve through the platform's list of
// positions (0x280 bytes, 16-aligned). Its code is in
// src/game/APropCurvePlatform.cpp. Its main vtable differs from
// APropPlatform's in slots 1, 32, 90 and 91 only.
class TPString8;
class APropCurvePlatform : public APropPlatform {
    TDECLARE_CLASS();

public:
    APropCurvePlatform();
    virtual ~APropCurvePlatform(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    // The three curve points are passed by value (slot 11 copies them).
    virtual void MoveAlongCurve(TVector4 a_vPos1, TVector4 a_vPos2, TVector4 a_vPos3,
                       TFLOAT a_fDeltaTime); // slot 90
    // The three curve points are passed by value (MoveAlongCurve copies them).
    virtual TBOOL GetCurvePosition(TVector4 a_vPos0, TVector4 a_vPos1, TVector4 a_vPos2,
                        TVector4 &a_rOut, TFLOAT a_fDeltaTime); // slot 91

    TVector4 m_vCurvePoint; // 0x260: the point of the curve it starts from
    TINT m_iReachedCurve;      // 0x270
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

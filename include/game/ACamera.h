#ifndef GAME_ACAMERA_H
#define GAME_ACAMERA_H

#include "game/AHudElement.h"
#include "game/ASandyHudBar.h"
#include "game/AWalkerBossBar.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AHudData.h"
#include "toshi/T2Locale.h"
#include "game/T2GUIElement.h"
#include "game/AGameplayData.h"
#include "toshi/TEvent.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"
#include "toshi/TVector2.h"
#include "toshi/TPlane.h"
#include "toshi/TMath.h"
#include "toshi/TMathFunctions.h"
#include "game/T2GUITransformFunctions.h"
#include "game/T2GUIElementAlpha.h"
#include "game/T2GUITextBoxFixedSize.h"
#include "game/AScreenConversion.h"
#include "game/ACameraCollisionEdge.h"

extern TFLOAT g_fDefaultFOV;

// A camera: its view (CameraMatrix at 0x10: the matrix, the shake matrix
// and the projection settings, as in de Blob's ACamera) and the six planes
// of the frustum it was last rendered with (0xB0).
class ACamera : public TObject {
    TDECLARE_CLASS();

public:
    ACamera();
    virtual ~ACamera();

    void LookAtPoint(const TVector4 &a_rcEye, const TVector4 &a_rcTarget);
    void LookAtDirection(const TVector4 &a_rcVec);
    // The rotations of the look direction, as in de Blob's ACamera.
    void RotateAroundWorldUp(TFLOAT a_fRotation);
    void RotateAroundRight(TFLOAT a_fRotation, TFLOAT a_fLimit);
    void RotateAroundAxis(const TVector4 &a_rcAxis, TFLOAT a_fRotation);
    void SetMatrix(const TMatrix44 &a_rcMatrix);
    void SetShakeMatrix(const TMatrix44 &a_rcShakeMatrix);
    // Copies (at most 6 of) the world planes the camera was rendered with.
    void SetViewPlanes(const TPlane *a_pPlanes, TINT a_iNumPlanes);
    // TRUE when the point is on the inner side of all six view planes.
    TBOOL IsPointInsideFrustum(const TVector4 &a_rcPoint);
    // Stand-ins for stripped members: one whose 0.0f follows the
    // constructor's constants, and four whose constants (1.0f; 1.0f; 1.0f and
    // 0.5f; 1.0f and 0.5f) sit between RotateAroundAxis's and
    // IsPointInsideFrustum's.
    static TFLOAT UnkStripped0() TSTRIPPED;
    static TFLOAT UnkStripped1() TSTRIPPED;
    static TFLOAT UnkStripped2() TSTRIPPED;
    static TFLOAT UnkStripped3(TFLOAT a_fValue) TSTRIPPED;
    static TFLOAT UnkStripped4(TFLOAT a_fValue) TSTRIPPED;

    // The camera's view (0x94 bytes). The matrix rows are right, up,
    // forward and translation.
    struct CameraMatrix {
        // Inlined into ACamera's constructor before the planes are built
        // (de Blob does this in ACamera::ResetCameraMatrix instead).
        CameraMatrix()
        {
            m_mMatrix = TMatrix44::IDENTITY;
            m_mShakeMatrix = TMatrix44::IDENTITY;
            m_fNear = 1.0f;
            m_fFar = 200.0f;
            m_fFOV = g_fDefaultFOV;
            m_fProjectionCentreX = 0.5f;
            m_fProjectionCentreY = 0.5f;
        }

        TMatrix44 m_mMatrix;          // 0x00
        TMatrix44 m_mShakeMatrix;     // 0x40
        TFLOAT m_fNear;               // 0x80
        TFLOAT m_fFar;                // 0x84
        TFLOAT m_fFOV;                // 0x88
        TFLOAT m_fProjectionCentreX;  // 0x8C
        TFLOAT m_fProjectionCentreY;  // 0x90
    };

    // Inline (TSTRIPPED: ACamera's unit has no out-of-line copy).
    TMatrix44 &GetMatrix() TSTRIPPED;
    // The translation row (the AI network editor moves its camera with it).
    void SetTranslation(const TVector4 &a_rcTranslation) TSTRIPPED;

    TUINT8 m_aUnk04[0xC];   // 0x4..0xF
    CameraMatrix m_oMatrix; // 0x10
    TUINT8 m_aUnkA4[0xC];   // 0xA4..0xAF
    TPlane m_aViewPlanes[6]; // 0xB0: the frustum planes (SetViewPlanes)
};

inline TMatrix44 &ACamera::GetMatrix()
{
    return m_oMatrix.m_mMatrix;
}

inline void ACamera::SetTranslation(const TVector4 &a_rcTranslation)
{
    GetMatrix().GetTranslation() = a_rcTranslation;
}

extern TVector4 s_oCameraDirection;
extern TVector4 s_afCameraTuning;

#endif

// Unit 0x7F01F368-0x7F01FB44: ACamera (include/game/ACamera.h). The HUD
// elements that were in this file before are their own units now
// (APlanktonWalkBar.cpp to AWalkerBossBar.cpp), each with its own "bad_alloc".

#include <new>
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/ANTCharEntity.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TRenderInterface.h"
#include "game/TUnk7F219FDC.h"
#include "game/AGUIPictureEntry.h"

TDEFINE_CLASS_NORUNTIME(ACamera, TObject, 0x10001, 1);

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

// The camera's static data, built by the unit's static initialiser: a
// point, the down direction, and a 60 degree field of view in radians.
TFLOAT lbl_80196B64 = DegToRad(60.0f);
TVector4 s_afCameraTuning(1339.0f, -10.0f, 1495.0f, 1.0f);
TVector4 s_oCameraDirection(0.0f, -1.0f, 0.0f, 1.0f);


ACamera::ACamera()
{
}

TFLOAT ACamera::UnkStripped0()
{
    return 0.0f;
}

ACamera::~ACamera()
{
}


void ACamera::LookAtPoint(const TVector4 &a_rcEye, const TVector4 &a_rcTarget)
{
    TVector4 vDir = a_rcTarget - a_rcEye;
    vDir.Normalise();
    LookAtDirection(vDir);
    m_oMatrix.m_mMatrix.SetTranslation(a_rcEye);
}

// Defined after its callers, so they call it (the original never inlines it).
void ACamera::LookAtDirection(const TVector4 &a_rcVec)
{
    m_oMatrix.m_mMatrix.LookAtDirection(a_rcVec, s_oCameraDirection);
}

void ACamera::RotateAroundWorldUp(TFLOAT a_fRotation)
{
    RotateAroundAxis(s_oCameraDirection, a_fRotation);
}

void ACamera::RotateAroundRight(TFLOAT a_fRotation, TFLOAT a_fLimit)
{
    TVector4 vDir = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vDir.AsArray()[3] = 1.0f;
    TVector4 vAxis;
    TQuaternion oQuat;
    vAxis.CrossProduct(vDir, s_oCameraDirection);
    vAxis.Normalise();
    oQuat.SetRotation(vAxis.AsVector3(), a_fRotation);
    TQuaternion::RotateVector(vDir, oQuat, vDir);
    TFLOAT fDot = TVector4::DotProduct3(vDir, s_oCameraDirection);
    TFLOAT fLimit = 1.0f - a_fLimit;
    if (fDot > fLimit) {
        oQuat.SetRotation(vAxis.AsVector3(), -Unk7F311134(fLimit));
        TQuaternion::RotateVector(vDir, oQuat, s_oCameraDirection);
    } else if (fDot < a_fLimit + -1.0f) {
        TVector4 vDown = s_oCameraDirection;
        vDown.Negate3(vDown);
        oQuat.SetRotation(vAxis.AsVector3(), Unk7F311134(fLimit));
        TQuaternion::RotateVector(vDir, oQuat, vDown);
    }
    LookAtDirection(vDir);
}

// a_rcAxis isn't used: the rotation is always around the world up (de
// Blob's retail code does the same).
void ACamera::RotateAroundAxis(const TVector4 &a_rcAxis, TFLOAT a_fRotation)
{
    TVector4 vDir = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vDir.AsArray()[3] = 1.0f;
    TQuaternion oQuat;
    oQuat.SetRotation(s_oCameraDirection.AsVector3(), a_fRotation);
    TQuaternion::RotateVector(vDir, oQuat, vDir);
    LookAtDirection(vDir);
}

void ACamera::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    m_oMatrix.m_mMatrix = a_rcMatrix;
}

void ACamera::SetShakeMatrix(const TMatrix44 &a_rcShakeMatrix)
{
    m_oMatrix.m_mShakeMatrix = a_rcShakeMatrix;
}

void ACamera::SetViewPlanes(const TPlane *a_pPlanes, TINT a_iNumPlanes)
{
    for (TINT i = 0; i < a_iNumPlanes && i < 6; i++)
        m_aViewPlanes[i] = a_pPlanes[i];
}

TFLOAT ACamera::UnkStripped1()
{
    return 1.0f;
}

TFLOAT ACamera::UnkStripped2()
{
    return 1.0f;
}

TFLOAT ACamera::UnkStripped3(TFLOAT a_fValue)
{
    return a_fValue == 1.0f ? 0.5f : a_fValue;
}

TFLOAT ACamera::UnkStripped4(TFLOAT a_fValue)
{
    return a_fValue == 1.0f ? 0.5f : a_fValue;
}

TBOOL ACamera::IsPointInsideFrustum(const TVector4 &a_rcPoint)
{
    for (TINT i = 0; i < 6; i++) {
        const TPlane &rPlane = m_aViewPlanes[i];
        if (rPlane.m_Normal.x * a_rcPoint.x + rPlane.m_Normal.y * a_rcPoint.y + rPlane.m_Normal.z * a_rcPoint.z - rPlane.m_fDistance > 0.0f)
            return TFALSE;
    }
    return TTRUE;
}

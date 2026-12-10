// Unit 0x7F01FCE8-0x7F0204C4: the camera manager (the object at
// lbl_80195670) and AFreeCamera (include/game/AFreeCamera.cpp).

#include <new>
#include "toshi/TInputInterface.h"
#include "toshi/TInputDeviceController.h"
#include "toshi/TVector4.h"
#include "toshi/TVector2.h"
#include "game/AApplication.h"
#include "game/ACameraHelper.h"
#include "game/TUnk7F01FFD8.h"
#include "game/AFreeCamera.h"

template <> TUnk7F01FCE8 *TSingleton<TUnk7F01FCE8>::ms_pSingleton = TNULL;

TUnk7F01FCE8::TUnk7F01FCE8()
{
    for (TINT i = 0; i < 4; i++) {
        m_apCameras[i] = new AFreeCamera();
        m_apUnk1C[i] = TNULL;
    }

    m_pUnk18 = TNULL;
    m_pUnk4 = m_apCameras[0];
}

TUnk7F01FCE8::~TUnk7F01FCE8()
{
    for (TINT i = 0; i < 4; i++) {
        if (m_pUnk4 == m_apCameras[i])
            m_pUnk4 = TNULL;
        delete m_apCameras[i];
    }

    if (m_pUnk4)
        delete m_pUnk4;
}

TBOOL TUnk7F01FCE8::Init()
{
    return TTRUE;
}

void TUnk7F01FCE8::Shutdown()
{
}

void TUnk7F01FCE8::Update(TFLOAT a_fDeltaTime)
{
    TINT iCount = 0;

    for (TINT i = 0; i < 4; i++) {
        if (m_apUnk1C[i]) {
            iCount++;
            m_apUnk1C[i]->Unk80012EBC_1(a_fDeltaTime);
        }
    }

    if (iCount == 0 && m_pUnk18)
        m_pUnk18->Unk80012EBC_1(a_fDeltaTime);
}

AFreeCamera *TUnk7F01FCE8::GetUnk4()
{
    return m_pUnk4;
}

AFreeCamera *TUnk7F01FCE8::GetCamera(TINT a_iIndex)
{
    return m_apCameras[a_iIndex];
}

TDEFINE_CLASS(AFreeCamera, ACamera, 0x10001, 16);

AFreeCamera::AFreeCamera()
    : ACamera()
{
}

AFreeCamera::~AFreeCamera()
{
}

TBOOL AFreeCamera::Unk7F01FFD8(TUnk7F01FFD8 *a_pObj)
{
    TVector2 vAxis;

    vAxis.x = a_pObj->m_pDevice->GetAxisFloat(TInputDeviceController::STICK_RIGHT, 0);
    vAxis.y = -a_pObj->m_pDevice->GetAxisFloat(TInputDeviceController::STICK_RIGHT, 1);
    TFLOAT fScale = 1.0f / 60.0f;

    Unk7F020380(vAxis.x * fScale);
    Unk7F0203A4(-(vAxis.y * fScale));

    vAxis.x = a_pObj->m_pDevice->GetAxisFloat(TInputDeviceController::STICK_LEFT, 0);
    vAxis.y = -a_pObj->m_pDevice->GetAxisFloat(TInputDeviceController::STICK_LEFT, 1);

    Unk7F020110(vAxis.y * fScale);
    Unk7F020248(vAxis.x * fScale);

    return TFALSE;
}

void AFreeCamera::Unk7F020110(TFLOAT a_fDistance)
{
    TVector4 vForward = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vForward.AsArray()[3] = 1.0f;

    TVector4 vResult;
    TVector4 vParam;
    TVector4 vSpeed;
    TVector4 vTemp;

    vTemp.Multiply(vForward, 10.0f);
    vSpeed = vTemp;
    vTemp.Multiply(vSpeed, a_fDistance);
    vParam = vTemp;

    TVector4 &rTranslation = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    vResult.Set(rTranslation.x + vParam.x, rTranslation.y + vParam.y, rTranslation.z + vParam.z, rTranslation.w);
    rTranslation = vResult;
}

void AFreeCamera::Unk7F020248(TFLOAT a_fDistance)
{
    TVector4 vForward = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    vForward.AsArray()[3] = 1.0f;

    TVector4 vResult;
    TVector4 vParam;
    TVector4 vSpeed;
    TVector4 vTemp;

    vTemp.Multiply(vForward, 10.0f);
    vSpeed = vTemp;
    vTemp.Multiply(vSpeed, a_fDistance);
    vParam = vTemp;

    TVector4 &rTranslation = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    vResult.Set(rTranslation.x + vParam.x, rTranslation.y + vParam.y, rTranslation.z + vParam.z, rTranslation.w);
    rTranslation = vResult;
}

// Stand-ins for stripped inline members; only their constants survive in the
// original file's .rodata. The real bodies are unknown.
TSTRIPPED TFLOAT AFreeCamera::UnkStripped1()
{
    return 1.0f;
}

TSTRIPPED TFLOAT AFreeCamera::UnkStripped2()
{
    return 10.0f;
}

void AFreeCamera::Unk7F020380(TFLOAT a_fAngle)
{
    RotateAroundWorldUp(-a_fAngle);
}

void AFreeCamera::Unk7F0203A4(TFLOAT a_fAngle)
{
    RotateAroundRight(-a_fAngle, 0.01f);
}

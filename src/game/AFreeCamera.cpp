// Unit 0x7F01FCE8-0x7F0204C4: the camera manager (the object at
// ACameraManager::ms_pSingleton) and AFreeCamera (include/game/AFreeCamera.cpp).

#include <new>
#include "toshi/TInputInterface.h"
#include "toshi/TInputDeviceController.h"
#include "toshi/TVector4.h"
#include "toshi/TVector2.h"
#include "game/AApplication.h"
#include "game/ACameraHelper.h"
#include "game/AStickEventView.h"
#include "game/AFreeCamera.h"

template <> ACameraManager *TSingleton<ACameraManager>::ms_pSingleton = TNULL;

ACameraManager::ACameraManager()
{
    for (TINT i = 0; i < 4; i++) {
        m_apCameras[i] = new AFreeCamera();
        m_apHelpers[i] = TNULL;
    }

    m_pCurrentHelper = TNULL;
    m_pCurrentCamera = m_apCameras[0];
}

ACameraManager::~ACameraManager()
{
    for (TINT i = 0; i < 4; i++) {
        if (m_pCurrentCamera == m_apCameras[i])
            m_pCurrentCamera = TNULL;
        delete m_apCameras[i];
    }

    if (m_pCurrentCamera)
        delete m_pCurrentCamera;
}

TBOOL ACameraManager::Init()
{
    return TTRUE;
}

void ACameraManager::Shutdown()
{
}

void ACameraManager::Update(TFLOAT a_fDeltaTime)
{
    TINT iCount = 0;

    for (TINT i = 0; i < 4; i++) {
        if (m_apHelpers[i]) {
            iCount++;
            m_apHelpers[i]->Unk80012EBC_1(a_fDeltaTime);
        }
    }

    if (iCount == 0 && m_pCurrentHelper)
        m_pCurrentHelper->Unk80012EBC_1(a_fDeltaTime);
}

AFreeCamera *ACameraManager::GetCurrentCamera()
{
    return m_pCurrentCamera;
}

AFreeCamera *ACameraManager::GetCamera(TINT a_iIndex)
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

TBOOL AFreeCamera::HandleSticks(AStickEventView *a_pObj)
{
    TVector2 vAxis;

    vAxis.x = a_pObj->m_pDevice->GetAxisFloat(TInputDeviceController::STICK_RIGHT, 0);
    vAxis.y = -a_pObj->m_pDevice->GetAxisFloat(TInputDeviceController::STICK_RIGHT, 1);
    TFLOAT fScale = 1.0f / 60.0f;

    Turn(vAxis.x * fScale);
    Tilt(-(vAxis.y * fScale));

    vAxis.x = a_pObj->m_pDevice->GetAxisFloat(TInputDeviceController::STICK_LEFT, 0);
    vAxis.y = -a_pObj->m_pDevice->GetAxisFloat(TInputDeviceController::STICK_LEFT, 1);

    MoveForward(vAxis.y * fScale);
    MoveRight(vAxis.x * fScale);

    return TFALSE;
}

// A stripped move (only its 1.0f/10.0f constants survive in the original's
// .rodata, before MoveForward's); the axis is a guess.
TSTRIPPED void AFreeCamera::UnkStripped1(TFLOAT a_fDistance)
{
    TVector4 vAxis = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_UP);
    vAxis.AsArray()[3] = 1.0f;

    m_oMatrix.m_mMatrix.SetTranslation(m_oMatrix.m_mMatrix.GetTranslation() + vAxis * 10.0f * a_fDistance);
}

void AFreeCamera::MoveForward(TFLOAT a_fDistance)
{
    TVector4 vForward = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vForward.AsArray()[3] = 1.0f;

    m_oMatrix.m_mMatrix.SetTranslation(m_oMatrix.m_mMatrix.GetTranslation() + vForward * 10.0f * a_fDistance);
}

// Another stripped move: its 1.0f/10.0f pair sits between MoveForward's and
// MoveRight's in the original's .rodata (the axis is a guess).
TSTRIPPED void AFreeCamera::UnkStripped2(TFLOAT a_fDistance)
{
    TVector4 vAxis = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_UP);
    vAxis.AsArray()[3] = 1.0f;

    m_oMatrix.m_mMatrix.SetTranslation(m_oMatrix.m_mMatrix.GetTranslation() + vAxis * 10.0f * a_fDistance);
}

void AFreeCamera::MoveRight(TFLOAT a_fDistance)
{
    TVector4 vRight = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    vRight.AsArray()[3] = 1.0f;

    m_oMatrix.m_mMatrix.SetTranslation(m_oMatrix.m_mMatrix.GetTranslation() + vRight * 10.0f * a_fDistance);
}

void AFreeCamera::Turn(TFLOAT a_fAngle)
{
    RotateAroundWorldUp(-a_fAngle);
}

void AFreeCamera::Tilt(TFLOAT a_fAngle)
{
    RotateAroundRight(-a_fAngle, 0.01f);
}

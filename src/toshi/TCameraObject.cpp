// Unit 0x7F2A3C18-0x7F2A40E0 (was the start of game/Unk7F2A3C18.cpp):
// TCameraObject (include/toshi/TCameraObject.h), as in OpenBarnyard. 13 of
// 15 functions match: in SetProjectionCentreX/Y the original keeps the
// first clamp's pointer in r11 and copies it to r10 for the second; every
// Min/Max form tried here builds it in r0/r9 (6 instructions differ).

#include <new>
#include "toshi/TCameraObject.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TRenderName.h"

// tan, in the C library.
extern "C" TFLOAT fn_7F3125F4(TFLOAT a_fValue);

// TMath::Max and Min: the code takes the values through references.
template <class T>
static inline const T &CamMax(const T &a_rA, const T &a_rB)
{
    const T *p = &a_rA;
    if (!(a_rA >= a_rB))
        p = &a_rB;
    return *p;
}

template <class T>
static inline const T &CamMin(const T &a_rA, const T &a_rB)
{
    const T *p = &a_rA;
    if (!(a_rA <= a_rB))
        p = &a_rB;
    return *p;
}

static inline TFLOAT DegToRad(TFLOAT a_fDeg)
{
    return a_fDeg * ((1.0f / 180.0f) * 3.1415927f);
}

TCameraObject::TCameraObject()
    : m_fNear(1.0f), m_fFar(100.0f), m_fFOV(DegToRad(90.0f)), m_eScaling(FOV_SCALING_TYPE_HORIZONTAL), m_eMode(0),
      m_fCentreX(0.5f), m_fCentreY(0.5f)
{
    m_bEnabled = TTRUE;
}

TCameraObject::~TCameraObject()
{
}

TFLOAT TCameraObject::SetNear(TFLOAT a_fNear)
{
    TFLOAT fOld = m_fNear;
    m_fNear = a_fNear;
    return fOld;
}

TFLOAT TCameraObject::SetFar(TFLOAT a_fFar)
{
    TFLOAT fOld = m_fFar;
    m_fFar = a_fFar;
    return fOld;
}

TFLOAT TCameraObject::SetFOV(TFLOAT a_fFOV)
{
    TFLOAT fOld = m_fFOV;
    a_fFOV = CamMax(DegToRad(1.0f), a_fFOV);
    a_fFOV = CamMin(DegToRad(180.0f), a_fFOV);
    m_fFOV = a_fFOV;
    return fOld;
}

TFLOAT TCameraObject::SetProjectionCentreX(TFLOAT a_fCentreX)
{
    TFLOAT fOld = m_fCentreX;
    a_fCentreX = CamMax(CamMin(a_fCentreX, 1.0f), 0.0f);
    m_fCentreX = a_fCentreX;
    return fOld;
}

TFLOAT TCameraObject::SetProjectionCentreY(TFLOAT a_fCentreY)
{
    TFLOAT fOld = m_fCentreY;
    a_fCentreY = CamMax(CamMin(a_fCentreY, 1.0f), 0.0f);
    m_fCentreY = a_fCentreY;
    return fOld;
}

TFLOAT TCameraObject::GetNear()
{
    return m_fNear;
}

TFLOAT TCameraObject::GetFar()
{
    return m_fFar;
}

TINT TCameraObject::GetScaling()
{
    return m_eScaling;
}

TFLOAT TCameraObject::GetFOV()
{
    return m_fFOV;
}

TFLOAT TCameraObject::GetProjectionCentreX()
{
    return m_fCentreX;
}

TFLOAT TCameraObject::GetProjectionCentreY()
{
    return m_fCentreY;
}

TTransformObject &TCameraObject::GetTransformObject()
{
    return m_TransformObject;
}

void TCameraObject::Render()
{
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();

    if (m_bEnabled) {
        // Assigned, not copy-constructed: the original copies the words
        // (TVector2's copy constructor would copy the floats).
        TRenderContext::PROJECTIONPARAMS oParams;
        oParams = pContext->GetProjectionParams();
        const TRenderContext::VIEWPORTPARAMS &rViewport = pContext->GetViewportParams();
        oParams.m_Centre.x = rViewport.fWidth * GetProjectionCentreX();
        oParams.m_Centre.y = rViewport.fHeight * GetProjectionCentreY();

        if (GetScaling() == FOV_SCALING_TYPE_HORIZONTAL) {
            TFLOAT fTan = fn_7F3125F4(GetFOV() * 0.5f);
            oParams.m_Proj.x = (rViewport.fWidth * 0.5f) / fTan;
            oParams.m_Proj.y = oParams.m_Proj.x;
            if (m_eMode == 0)
                oParams.m_Proj.y *= TRenderInterface::GetSingleton()->GetPixelAspectRatio();
        } else {
            TFLOAT fTan = fn_7F3125F4(GetFOV() * 0.5f);
            oParams.m_Proj.y = (rViewport.fHeight * 0.5f) / fTan;
            oParams.m_Proj.x = oParams.m_Proj.y;
            if (m_eMode == 0)
                oParams.m_Proj.x *= 1.0f / TRenderInterface::GetSingleton()->GetPixelAspectRatio();
        }

        oParams.m_fNearClip = GetNear();
        oParams.m_fFarClip = GetFar();
        pContext->SetProjectionParams(oParams);

        if (m_eMode == 0)
            pContext->SetCameraMode(0);
        else if (m_eMode == 1)
            pContext->SetCameraMode(1);

        TMatrix44 oMatrix;
        GetTransformObject().GetLocalMatrixImp(oMatrix);
        oMatrix.InvertOrthogonal();
        pContext->SetWorldViewMatrix(oMatrix);
        pContext->SetModelViewMatrix(oMatrix);
        pContext->Update();
    }
}

// Unit 0x7F2A5C84-0x7F2A64BC (in the old toshi/TModel.cpp):
// TRenderContext (include/toshi/TRenderContext.h), as in OpenBarnyard.

#define TOSHI_TRENDERCONTEXT_CPP
#include <new>
#include "toshi/TRenderContext.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TRenderName.h"

static inline TFLOAT DegToRad(TFLOAT a_fDeg)
{
    return a_fDeg * ((1.0f / 180.0f) * 3.1415927f);
}

TRenderContext::TRenderContext(TRenderInterface *a_pRenderer)
    : m_pRenderer(a_pRenderer), m_eFlags(FLAG_DIRTY), m_uiClipFlags(0x3F), m_iClipFlags(0), m_eCameraMode(0),
      m_pCurrentSkeletonInstance(TNULL), m_AmbientColor(1.0f, 1.0f, 1.0f, 0.0f), m_FogColor(1.0f, 1.0f, 1.0f, 0.0f),
      m_vFogParams(1.0f, 1.0f, 1.0f, 1.0f), m_vUnk180(0.5f, 0.5f, 0.5f, 0.0f), m_vUnk190(1.0f, 1.0f, 1.0f),
      m_vUnk19C(0.6f, 0.4f), m_fFogDistanceStart(10.0f), m_fFogDistanceEnd(1000.0f), m_fAlphaBlend(1.0f),
      m_fDistanceFade(1.0f), m_fShadeCoefficient(0.0f), m_bUnk3BC(TFALSE), m_pCamera(TNULL)
{
    VIEWPORTPARAMS &rParams = m_oParams;
    // The original sets all of the viewport in each branch.
    if (a_pRenderer->GetCurrentDevice() != TNULL) {
        TFLOAT fWidth = (TFLOAT)a_pRenderer->GetCurrentDevice()->GetMode()->GetWidth();
        TFLOAT fHeight = (TFLOAT)a_pRenderer->GetCurrentDevice()->GetMode()->GetHeight();
        rParams.fX = 0.0f;
        rParams.fY = 0.0f;
        rParams.fWidth = fWidth;
        rParams.fHeight = fHeight;
        rParams.fMinZ = 0.0f;
        rParams.fMaxZ = 1.0f;
    } else {
        rParams.fX = 0.0f;
        rParams.fY = 0.0f;
        rParams.fWidth = 640.0f;
        rParams.fHeight = 480.0f;
        rParams.fMinZ = 0.0f;
        rParams.fMaxZ = 1.0f;
    }

    m_ProjParams.SetFromFOV(m_oParams.fWidth, m_oParams.fHeight, DegToRad(90.0f), 1.0f, 1000.0f);

    m_oModelViewMatrix.Identity();
    m_oWorldViewMatrix.Identity();
    m_eFlags |= FLAG_DIRTY_VIEWMODELMATRIX | FLAG_DIRTY_WORLDMODELMATRIX;

    m_AmbientColor.Set(0.0f, 0.0f, 0.0f, 0.0f);
}

TRenderContext::~TRenderContext()
{
}

void TRenderContext::SetModelViewMatrix(const TMatrix44 &a_rMatrix)
{
    m_eFlags |= FLAG_DIRTY_WORLDMODELMATRIX | FLAG_DIRTY_VIEWMODELMATRIX;
    m_oModelViewMatrix = a_rMatrix;
    m_eFlags &= ~(FLAG_HAS_MODELWORLDMATRIX | FLAG_UNK4);
}

void TRenderContext::SetWorldViewMatrix(const TMatrix44 &a_rMatrix)
{
    m_eFlags |= FLAG_DIRTY_WORLDMODELMATRIX;
    m_oWorldViewMatrix = a_rMatrix;
    m_eFlags &= ~(FLAG_HAS_MODELWORLDMATRIX | FLAG_HAS_VIEWWORLDMATRIX | FLAG_UNK5 | FLAG_HAS_WORLDPLANES |
                  FLAG_HAS_GUARDWORLDPLANES);
}

const TMatrix44 &TRenderContext::GetViewWorldMatrix()
{
    if (!(m_eFlags & FLAG_HAS_VIEWWORLDMATRIX)) {
        m_oViewWorldMatrix.InvertOrthogonal(m_oWorldViewMatrix);
        m_eFlags |= FLAG_HAS_VIEWWORLDMATRIX;
    }
    return m_oViewWorldMatrix;
}

void TRenderContext::SetViewportParameters(const VIEWPORTPARAMS &a_rParams)
{
    m_oParams = a_rParams;
    SetDirty(TTRUE);
}

void TRenderContext::SetProjectionParams(const PROJECTIONPARAMS &a_rParams)
{
    m_ProjParams = a_rParams;
    SetDirty(TTRUE);
}

void TRenderContext::SetCameraMode(TINT a_eMode)
{
    m_eCameraMode = a_eMode;
    SetDirty(TTRUE);
}

void TRenderContext::SetFogDistance(TFLOAT a_fStart, TFLOAT a_fEnd)
{
    m_fFogDistanceStart = a_fStart;
    m_fFogDistanceEnd = a_fEnd;
    SetDirty(TTRUE);
}

void TRenderContext::SetDirty(TBOOL a_bDirty)
{
    if (a_bDirty) {
        m_eFlags |= FLAG_DIRTY;
        m_eFlags &= ~(FLAG_UNK4 | FLAG_UNK5 | FLAG_HAS_WORLDPLANES | FLAG_HAS_GUARDWORLDPLANES);
    } else {
        m_eFlags &= ~FLAG_DIRTY;
    }
}

TBOOL TRenderContext::IsDirty() const
{
    return m_eFlags & FLAG_DIRTY;
}

const TPlane *TRenderContext::GetWorldPlanes()
{
    if (!(m_eFlags & FLAG_HAS_WORLDPLANES)) {
        const TMatrix44 &rViewWorld = GetViewWorldMatrix();
        // The original compares the pointers signed (cmpw), after the
        // first plane; no index loop form tried gives that.
        const TPlane *pIn = m_aFrustumPlanes;
        TPlane *pOut = m_aWorldPlanes;
        do {
            TMatrix44::TransformPlaneOrthogonal(*pOut, rViewWorld, *pIn);
            pIn++;
            pOut++;
        } while ((TINT)pIn <= (TINT)&m_aFrustumPlanes[NUM_PLANES - 1]);
        m_eFlags |= FLAG_HAS_WORLDPLANES;
    }
    return m_aWorldPlanes;
}

const TPlane *TRenderContext::GetGuardWorldPlanes()
{
    if (!(m_eFlags & FLAG_HAS_GUARDWORLDPLANES)) {
        const TMatrix44 &rViewWorld = GetViewWorldMatrix();
        // The original compares the pointers signed (cmpw), after the
        // first plane; no index loop form tried gives that.
        const TPlane *pIn = m_aGuardPlanes;
        TPlane *pOut = m_aGuardWorldPlanes;
        do {
            TMatrix44::TransformPlaneOrthogonal(*pOut, rViewWorld, *pIn);
            pIn++;
            pOut++;
        } while ((TINT)pIn <= (TINT)&m_aGuardPlanes[NUM_PLANES - 1]);
        m_eFlags |= FLAG_HAS_GUARDWORLDPLANES;
    }
    return m_aGuardWorldPlanes;
}

void TRenderContext::GetWorldPlanes(TPlane *a_pOutPlanes, TINT a_iNumPlanes)
{
    const TPlane *pWorldPlanes = GetWorldPlanes();
    for (TINT i = 0; i < a_iNumPlanes; i++)
        a_pOutPlanes[i] = pWorldPlanes[i];
}

TINT TRenderContext::CullSphereToFrustum(const TSphere &a_rSphere, const TPlane *a_pPlanes, TINT a_iClipFlags,
                                         TINT a_iClipFlagsMask)
{
    TINT iLeftPlanes = a_iClipFlags & a_iClipFlagsMask;
    TINT iPlaneFlag = 1;

    while (iLeftPlanes != 0) {
        if (iLeftPlanes & iPlaneFlag) {
            TFLOAT fDist = ((const TVector4 &)a_rSphere).DotProduct3((const TVector4 &)*a_pPlanes) - a_pPlanes->m_fDistance;
            if (fDist > a_rSphere.m_fRadius)
                return -1;
            if (fDist < -a_rSphere.m_fRadius)
                a_iClipFlags &= ~iPlaneFlag;
            iLeftPlanes &= ~iPlaneFlag;
        }
        iPlaneFlag <<= 1;
        a_pPlanes++;
    }
    return a_iClipFlags;
}

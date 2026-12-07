// Unit 0x7F055728-0x7F05DBBC: the render manager (TUnk7F055728) and the
// model/texture code after it.
#include <new>
#include "game/AApplication.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F057970.h"
#include "game/TUnk80195870.h"
#include "game/ACamera.h"
#include "game/AFXMaterial.h"
#include "game/AFXMesh.h"
#include "game/AFXShaderHAL.h"
#include "game/ANTWorldMaterial.h"
#include "game/ASkinMaterial.h"
#include "game/ASkinMaterialHAL.h"
#include "game/AWorldMaterial.h"
#include "toshi/TModel.h"
#include "toshi/TSkeleton.h"
#include "game/TUnk7F054400.h"
#include "game/TUnk7F2A7624.h"
#include "game/TUnk7F05ABDC.h"
#include "toshi/TManagedModel.h"
#include "toshi/TDebug.h"
#include "toshi/T2DList.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/Unk7F2A40E0.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector2.h"
#include "game/ASysMesh.h"
#include "game/ALoadingScreenState.h"
#include "game/ASysMaterial.h"
#include "game/TUnk7F311134.h"
#include "toshi/TMath.h"
#include "toshi/TResource.h"
#include "toshi/TShader.h"
#include "toshi/TTRB.h"
#include "game/ASSeqController.h"
#include "game/ATerrainInterface.h"
#include "game/TUnk80195C20.h"
#include "game/AFXShader.h"
#include "game/ASkinShader.h"
#include "game/AStaticInstanceShader.h"
#include "game/ASysShader.h"
#include "game/AWorldShader.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AMultiViewportManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnkGUIElement.h"
#include "game/AFXShaderHAL.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/AModelLoader.h"
#include "game/ASkinShaderHAL.h"
#include "game/ASpriteShaderHAL.h"
#include "game/ASysShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F059C10.h"
#include "game/TUnk80195864.h"
#include "toshi/TCameraObject.h"
#include "toshi/TPlane.h"
#include "toshi/TQuaternion.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderContext.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F1ACA78.h"

TUnk7F055728::TUnk7F055728()
    : m_iUnk04(0), m_pUnk8(TNULL), m_pUnkC(TNULL), m_pUnk10(TNULL), m_fUnk14(70.0f), m_iUnk18(0), m_iUnk1C(0), m_iUnk20(0),
      m_iUnk24(0), m_iUnk30(0), m_oEmitter(this)
{
    m_bUnk50 = TTRUE;
    m_pUnk48 = TNULL;
    m_pUnk4C = TNULL;
    m_iUnk54 = 0;
    m_iUnk58 = 0;
}

TUnk7F055728::~TUnk7F055728()
{
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->Destroy();
    delete TRenderInterface::ms_pSingleton;
}

TBOOL Unk7F062284(TUnk7F055728 *) __asm__("fn_7F062284");

TBOOL TUnk7F055728::Init()
{
    TOrderTable::CreateStaticData(0x244, 0x7D0);
    return Unk7F062284(this) == 1;
}

void TUnk7F055728::Unk7F055F20(const TCHAR *a_szUnk)
{
    m_pUnk4C = new TUnk7F057970;
    m_pUnk4C->Init(a_szUnk);
}

void TUnk7F055728::Unk7F055F70()
{
    if (m_pUnk4C)
        delete m_pUnk4C;
    m_pUnk4C = TNULL;
}

void TUnk7F055728::Unk7F056314()
{
    TINT iData;
    m_oEmitter.Throw(&iData);
}

void TUnk7F055728::Unk7F056808(TFLOAT) {}

TBOOL TUnk7F055728::Unk7F056AE4(TVector4 *a_pUnk1, TVector4 *a_pUnk2)
{
    return Unk7F056B20(a_pUnk1, a_pUnk2, 0.0f, 0.0f, 0.0f, 0.0f) == 0;
}

// The side codes: 1/2 off the left/right edge, 3/4 off the top/bottom, 5-8
// the corners (top left, top right, bottom left, bottom right).
TINT TUnk7F055728::Unk7F056B20(TVector4 *a_pPoint, TVector4 *a_pScreen, TFLOAT a_fLeft, TFLOAT a_fRight, TFLOAT a_fTop,
                               TFLOAT a_fBottom)
{
    TRenderContext *pOld = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TRenderInterface::ms_pSingleton->SetCurrentContext(m_pUnk8->m_pRenderCtx);
    m_pUnkC->Render();
    TRenderInterface::ms_pSingleton->SetCurrentContext(pOld);
    TFLOAT *pParams = (TFLOAT *)&m_pUnk8->m_pRenderCtx->m_oParams;
    TFLOAT fHeight = pParams[3];
    TFLOAT fWidth = pParams[2];

    TVector4 vCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().AsBasisVector4(BASISVECTOR_TRANSLATION);
    TVector4 vForward = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD);
    vForward.w = 1.0f;
    TVector4 vDown = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().AsBasisVector4(BASISVECTOR_UP);
    vDown.Negate3();
    vDown.w = 1.0f;
    TVector4 vDelta;
    vDelta.Substract(*a_pPoint, vCamera);
    vDelta.Normalise();
    if (!(vDelta.AsVector3().MagnitudeSq() >= 0.01f)) {
        a_pScreen->y = a_pScreen->x = -1.0f;
        return 9;
    }

    TBOOL bInX;
    TBOOL bInY;
    TBOOL bLeft = TFALSE;
    TBOOL bTop = TFALSE;
    TFLOAT fHalfFOV = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->m_oMatrix.m_fFOV * 0.5f;
    TFLOAT fHalfFOVY = fHalfFOV * fHeight / fWidth;
    TFLOAT fHalfHeight = fHeight * 0.5f;
    TFLOAT fHalfWidth = fWidth * 0.5f;
    TFLOAT fMaxLeft = fHalfFOV * (fHalfWidth - a_fLeft) / fHalfWidth;
    TFLOAT fMaxRight = fHalfFOV * (fHalfWidth - a_fRight) / fHalfWidth;
    TFLOAT fMaxTop = fHalfFOVY * (fHalfHeight - a_fTop) / fHalfHeight;
    TFLOAT fMaxBottom = fHalfFOVY * (fHalfHeight - a_fBottom) / fHalfHeight;
    TFLOAT fUp = vDown.Unk7F299154(vDelta);
    TVector4 vFlat = vDelta - vDown * fUp;
    if (!(vFlat.MagnitudeSq() >= 0.0001f)) {
        a_pScreen->x = fHalfWidth;
        bInX = TFALSE;
        bInY = TFALSE;
        if (!(fUp <= 0.0f))
            a_pScreen->y = a_fTop;
        else
            a_pScreen->y = fHeight - a_fBottom;
    } else {
        vFlat.Normalise();
        TFLOAT fCos = vFlat.Unk7F299154(vForward);
        TMath::Clip(fCos, -1.0f, 1.0f);
        TVector4 vSide;
        vSide.CrossProduct(vFlat, vForward);
        TFLOAT fSide = vSide.Unk7F299154(vDown);
        TFLOAT fAngle = Unk7F311134(fCos) * TMath::Sign(fSide);
        if (!(fAngle < -fMaxLeft) && !(fAngle > fMaxRight)) {
            bInX = TTRUE;
            a_pScreen->x = (fWidth * fAngle / fHalfFOV + fWidth) * 0.5f;
        } else if (!(fAngle >= 0.0f)) {
            a_pScreen->x = a_fLeft;
            bInX = TFALSE;
            bLeft = TTRUE;
        } else {
            a_pScreen->x = fWidth - a_fRight;
            bInX = TFALSE;
        }

        TFLOAT fCosY = vFlat.Unk7F299154(vDelta);
        TMath::Clip(fCosY, -1.0f, 1.0f);
        TFLOAT fAngleY = Unk7F311134(fCosY) * TMath::Sign(-fUp);
        if (!(fAngleY < -fMaxTop) && !(fAngleY > fMaxBottom)) {
            bInY = TTRUE;
            a_pScreen->y = (fHeight * fAngleY / fHalfFOVY + fHeight) * 0.5f;
        } else if (!(fAngleY >= 0.0f)) {
            a_pScreen->y = a_fTop;
            bTop = TTRUE;
            bInY = TFALSE;
        } else {
            a_pScreen->y = fHeight - a_fBottom;
            bInY = TFALSE;
        }
    }

    if (!bInX && bInY)
        return bLeft ? 1 : 2;
    if (bInX && !bInY)
        return bTop ? 3 : 4;
    if (!bInX && !bInY) {
        if (bTop)
            return bLeft ? 5 : 6;
        return !bLeft ? 8 : 7;
    }
    return 0;
}

// Hands the camera's frustum planes (turned around) to the entity manager
// and the model manager.
void TUnk7F055728::Unk7F055888()
{
    TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TPlane aPlanes[6];
    pContext->GetWorldPlanes(aPlanes, 6);
    for (TINT i = 0; i < 6; i++) {
        TVector4 &rPlane = aPlanes[i].AsVector4();
        rPlane.x = -rPlane.x;
        rPlane.y = -rPlane.y;
        rPlane.z = -rPlane.z;
        rPlane.w = -rPlane.w;
    }
    if (ANTEntityManager::ms_iUnk04 != 0)
        ANTEntityManager::ms_pSingleton->Unk7F081680(aPlanes, 6);
    TBOOL bModels = TTRUE;
    if (TUnk80195870::ms_pSingleton == TNULL)
        bModels = TFALSE;
    if (bModels)
        TUnk80195870::ms_pSingleton->Unk7F05A320(aPlanes, 6);
}

// The movie player's slots up to the one this unit calls.
class AMoviePlayerSlots {
public:
    TUINT8 m_aUnk00[0x20];
    virtual ~AMoviePlayerSlots();
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual TBOOL Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk10() = 0;
    static AMoviePlayerSlots *ms_pSingleton __asm__("_t10TSingleton1Z12AMoviePlayer.ms_pSingleton");
};

void TUnk7F055728::Unk7F0567A8(TFLOAT)
{
    AMoviePlayerSlots *pSingleton = AMoviePlayerSlots::ms_pSingleton;
    TBOOL bPlayer = TTRUE;
    if (pSingleton == TNULL)
        bPlayer = TFALSE;
    AMoviePlayerSlots *pPlayer = TNULL;
    if (bPlayer)
        pPlayer = pSingleton;
    if (pPlayer != TNULL)
        pPlayer->Unk10();
}

// Sets the camera object up from a camera's matrix and projection settings.
void TUnk7F055728::Unk7F05680C(const TMatrix44 *a_pMatrix, ACamera *a_pCamera)
{
    m_pUnkC->SetProjectionCentreX(a_pCamera->m_oMatrix.m_fProjectionCentreX);
    m_pUnkC->SetProjectionCentreY(a_pCamera->m_oMatrix.m_fProjectionCentreY);
    m_pUnkC->SetFOV(a_pCamera->m_oMatrix.m_fFOV);
    m_pUnkC->GetTransformObject().SetMatrix(*a_pMatrix);
    m_pUnkC->SetFar(m_fUnk14);
    m_pUnkC->SetNear(a_pCamera->m_oMatrix.m_fNear);
}

// Projects a view-space point to the screen (x and y of the point are
// replaced; both are 0 if it is in front of the near plane).
void TUnk7F055728::Unk7F0568A8(TVector3 *a_pPoint)
{
    TRenderContext *pOld = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TRenderInterface::ms_pSingleton->SetCurrentContext(m_pUnk8->m_pRenderCtx);
    m_pUnkC->Render();
    TRenderInterface::ms_pSingleton->SetCurrentContext(pOld);
    TRenderContext *pContext = m_pUnk8->m_pRenderCtx;
    TVector3 vView;
    const TRenderContext::PROJECTIONPARAMS &rProj = pContext->m_ProjParams;
    TMatrix44::TransformVector(vView, pContext->m_oWorldViewMatrix, *a_pPoint);
    if (!(vView.z >= rProj.m_fNearClip)) {
        a_pPoint->x = -100.0f;
        a_pPoint->y = -100.0f;
    } else {
        TFLOAT fInv = 1.0f / vView.z;
        TFLOAT fX = vView.x * fInv;
        TFLOAT fY = vView.y * fInv;
        TFLOAT fOutX = rProj.m_Proj.x * fX + pContext->m_ProjParams.m_Centre.x;
        TFLOAT fOutY = rProj.m_Proj.y * fY + rProj.m_Centre.y;
        a_pPoint->x = fOutX;
        a_pPoint->y = fOutY;
    }
}

// The screen position of a world point, as seen from a camera; TFALSE if it
// is behind the near plane.
TBOOL TUnk7F055728::Unk7F056984(void *a_pCamera, TVector4 *a_pPoint, TVector4 *a_pOut)
{
    TRenderContext *pOld = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TRenderInterface::ms_pSingleton->SetCurrentContext(m_pUnk8->m_pRenderCtx);
    m_pUnkC->Render();
    TRenderInterface::ms_pSingleton->SetCurrentContext(pOld);
    TRenderContext::PROJECTIONPARAMS *pProj = &m_pUnk8->m_pRenderCtx->m_ProjParams;
    TMatrix44 mView = ((ACamera *)a_pCamera)->GetMatrix();
    mView.InvertOrthogonal();
    TVector3 vView;
    TMatrix44::TransformVector(vView, mView, *(TVector3 *)a_pPoint);
    TFLOAT fInv = 1.0f / vView.z;
    a_pOut->x = pProj->m_Proj.x * (vView.x * fInv) + pProj->m_Centre.x;
    a_pOut->y = pProj->m_Proj.y * (vView.y * fInv) + pProj->m_Centre.y;
    if (vView.z < pProj->m_fNearClip || !(vView.z <= pProj->m_fFarClip))
        return TFALSE;
    return TTRUE;
}

void TUnk7F055728::Unk7F056888(TFLOAT *a_pOut)
{
    TFLOAT *pParams = (TFLOAT *)&m_pUnk8->m_pRenderCtx->m_oParams;
    a_pOut[0] = pParams[2];
    a_pOut[1] = pParams[3];
}

// A ray from a camera through a screen position: the origin and the
// direction in world space.
void TUnk7F055728::Unk7F05708C(ACamera *a_pCamera, const TVector2 *a_pScreen, TVector3 *a_pOrigin, TVector3 *a_pDir)
{
    TQuaternion oRot;
    const TMatrix44 &rMatrix = a_pCamera->GetMatrix();
    const TVector3 *pPos = (const TVector3 *)&rMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    TMatrix44::Unk7F293890(oRot, rMatrix);
    Unk7F0570F4(pPos, &oRot, a_pScreen, a_pOrigin, a_pDir);
}

void TUnk7F055728::Unk7F0570F4(const TVector3 *a_pPos, const TQuaternion *a_pRot, const TVector2 *a_pScreen,
                               TVector3 *a_pOrigin, TVector3 *a_pDir)
{
    TRenderContext *pOld = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TRenderInterface::ms_pSingleton->SetCurrentContext(m_pUnk8->m_pRenderCtx);
    m_pUnkC->Render();
    TRenderInterface::ms_pSingleton->SetCurrentContext(pOld);
    TRenderContext::PROJECTIONPARAMS *pProj = &m_pUnk8->m_pRenderCtx->m_ProjParams;
    TVector3 vRay;
    vRay.x = (a_pScreen->x - pProj->m_Centre.x) / pProj->m_Proj.x;
    vRay.y = (a_pScreen->y - pProj->m_Centre.y) / pProj->m_Proj.y;
    vRay.z = 1.0f;
    TMatrix44 mRot;
    mRot.SetFromQuaternion(*a_pRot);
    *(TVector3 *)&mRot.GetTranslation() = *a_pPos;
    TMatrix44::TransformVector(*a_pDir, mRot, vRay);
    *a_pOrigin = TVector3::VEC_ZERO;
    TMatrix44::TransformVector(*a_pOrigin, mRot, *a_pOrigin);
    *a_pDir -= *a_pOrigin;
    a_pDir->Normalize();
}

void TUnk7F055728::Unk7F057484()
{
    m_pUnk10->Unk01();
    m_pUnk8->Unk01();
}

extern TUnk80195864 *lbl_80195864 __asm__("lbl_80195864");
extern TUINT8 lbl_800B7FA0[] __asm__("lbl_800B7FA0");

// Sets the context's ambient colour from the first packed colour.
void TUnk7F055728::Unk7F057580()
{
    Unk7F057650();
    TINT iR = lbl_80195864->m_aucSource0[0];
    TINT iG = lbl_80195864->m_aucSource0[1];
    TINT iB = lbl_80195864->m_aucSource0[2];
    TVector4 &rColour = ms_pSingleton->m_pUnk8->m_pRenderCtx->m_AmbientColor;
    rColour.x = (TFLOAT)iR * (1.0f / 255.0f);
    rColour.w = 0.0f;
    rColour.y = (TFLOAT)iG * (1.0f / 255.0f);
    rColour.z = (TFLOAT)iB * (1.0f / 255.0f);
}

// Interpolates two matrices row by row.
void Unk7F0578F4(TMatrix44 *a_pOut, const TMatrix44 *a_pStart, const TMatrix44 *a_pFinish, TFLOAT a_fT) __asm__("fn_7F0578F4");

void Unk7F0578F4(TMatrix44 *a_pOut, const TMatrix44 *a_pStart, const TMatrix44 *a_pFinish, TFLOAT a_fT)
{
    TVector4 *pOut = (TVector4 *)a_pOut;
    const TVector4 *pStart = (const TVector4 *)a_pStart;
    const TVector4 *pFinish = (const TVector4 *)a_pFinish;
    pOut[0].Lerp4(pStart[0], pFinish[0], a_fT);
    pOut[1].Lerp4(pStart[1], pFinish[1], a_fT);
    pOut[2].Lerp4(pStart[2], pFinish[2], a_fT);
    pOut[3].Lerp4(pStart[3], pFinish[3], a_fT);
}

void TUnk7F059C10::Unk7F059D54(TFLOAT a_fValue)
{
    m_pUnk2C->Unk7F05D414();
    m_fUnk28 = a_fValue;
}

void TUnk7F059C10::Unk7F059D94(TFLOAT a_fValue)
{
    m_pUnk2C->Unk7F05D508(a_fValue);
    m_fUnk28 = a_fValue;
}

TUnk7F059C10::TUnk7F059C10(void *a_pUnk4, void *a_pUnk8)
    : m_pUnk4(a_pUnk4), m_pUnk8((TUnk7F086FF4 *)a_pUnk8)
{
    m_pUnk0 = this;
    m_vUnk10.Set(1.0f, 1.0f, 1.0f, 1.0f);
    m_fUnk28 = 1.0f;
    m_iUnk20 = 0;
    m_iUnk24 = 0;
    m_pUnk2C = TNULL;
}

// The world matrix of bone a_iBone: the bone's current transform with its
// position scaled by 0x10, then turned and moved by the owner's rotation and
// translation.
void TUnk7F059C10::Unk7F059C54(TINT a_iBone, TMatrix44 &a_rOut)
{
    TMatrix44 mBone;
    ((TUnk7F2A40E0 *)m_pUnk2C->m_pUnk04)->m_pModelInstance->m_pSkeletonInstance->GetBoneTransformCurrent(a_iBone, mBone);
    mBone.GetTranslation().Multiply(m_vUnk10);
    a_rOut.SetFromQuaternion(*(const TQuaternion *)m_pUnk4);
    a_rOut.GetTranslation() = m_pUnk8->m_vUnk00;
    TMatrix44 mOwner = a_rOut;
    a_rOut.Multiply(mOwner, mBone);
}

// Creates the shaders, the model loader and the keyframe library manager,
// then sets the fog and the ambient colour from the lighting object.
TBOOL TUnk7F055728::Unk55CD0()
{
    (new AWorldShaderHAL)->Create();
    (new ASkinShaderHAL)->Create();
    (new AFXShaderHAL)->Create();
    (new ASysShaderHAL)->Create();
    (new ASpriteShaderHAL)->Create();
    Unk7F05724C();
    (new AModelLoader)->Unk7F0603E0();
    new AKeyFrameLibraryManager;
    TUnk80195864 *pLight = lbl_80195864;
    TINT iR = pLight->m_aucUnk18[0];
    TINT iG = pLight->m_aucUnk18[1];
    TINT iB = pLight->m_aucUnk18[2];
    TRenderContext *pContext = m_pUnk8->m_pRenderCtx;
    TVector4 &rFog = pContext->m_FogColor;
    rFog.x = (TFLOAT)iR * (1.0f / 255.0f);
    rFog.w = 0.0f;
    rFog.y = (TFLOAT)iG * (1.0f / 255.0f);
    rFog.z = (TFLOAT)iB * (1.0f / 255.0f);
    pContext->SetFogDistance(m_fUnk14 * pLight->m_fUnk10, m_fUnk14 * pLight->m_fUnk14);
    TBOOL bFog = TTRUE;
    if (pLight->m_ucUnk30 == 0)
        bFog = TFALSE;
    if (bFog)
        pContext->m_eFlags |= TRenderContext::FLAG_FOG;
    else
        pContext->m_eFlags &= ~TRenderContext::FLAG_FOG;
    Unk7F057580();
    return TTRUE;
}

// The renderer's slots as the update uses them (slot 5 takes the frame time).
class TRenderInterfaceSlots {
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05(TFLOAT a_fDeltaTime) = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
};

class TUnk7F2B38EC {
public:
    static void Unk7F2B3964() __asm__("Unk7F2B3964__12TUnk7F2B38EC");
};

void Unk7F2B2580(TViewport *a_pViewport, TINT a_iUnk) __asm__("AllowDepthClear__9TViewporti");
void Unk7F2BA864(TUnk7F2BA68C *a_pGUI) __asm__("fn_7F2BA864");
void Unk7F05FD70(TUnk7F05EF50 *a_pManager, TFLOAT a_fDeltaTime) __asm__("Unk7F05FD70__12TUnk7F05EF50f");
// The viewport manager's update, which the original calls with the frame time in f1.
void Unk7F055258(AMultiViewportManager *a_pManager, TFLOAT a_fDeltaTime) __asm__("Unk7F055258__21AMultiViewportManager");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

// The per-frame update: renders the world through the camera (or the
// split-screen viewports) and the GUI.
void TUnk7F055728::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk58 != 0) {
        m_iUnk58 = 0;
        return;
    }
    TINT iUnk74 = g_oTheApp.m_unk74;
    TRenderInterfaceSlots *pRenderer = (TRenderInterfaceSlots *)TRenderInterface::ms_pSingleton;
    AMoviePlayerSlots *pSingleton = AMoviePlayerSlots::ms_pSingleton;
    TBOOL bPlayer = TTRUE;
    if (pSingleton == TNULL)
        bPlayer = TFALSE;
    AMoviePlayerSlots *pPlayer = TNULL;
    if (bPlayer)
        pPlayer = pSingleton;
    TINT iMovie = 0;
    if (pPlayer != TNULL) {
        if (pPlayer->Unk05() != 0)
            iMovie = 1;
    }
    Unk7F056314();
    TUnk7F2B38EC::Unk7F2B3964();
    pRenderer->Unk05(a_fDeltaTime);
    pRenderer->Unk06();
    if (iMovie == 1)
        Unk7F0567A8(a_fDeltaTime);
    if (iUnk74 == 1 && iMovie == 0) {
        TBOOL bMulti = TTRUE;
        if (AMultiViewportManager::ms_pSingleton == TNULL)
            bMulti = TFALSE;
        if (bMulti && AMultiViewportManager::ms_pSingleton->Unk7F055480() != 0) {
            if (g_oTheApp.m_unk78 == 0) {
                TINT iData;
                m_oEmitter.Throw(&iData);
                Unk7F05FD70(lbl_801958A0, a_fDeltaTime);
            }
            Unk7F055258(AMultiViewportManager::ms_pSingleton, a_fDeltaTime);
        } else {
            AFreeCamera *pCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4();
            TMatrix44 mView = ((ACamera *)pCamera)->GetMatrix();
            TMatrix44 mCopy = mView;
            mView.Multiply(mCopy, ((ACamera *)pCamera)->m_oMatrix.m_mShakeMatrix);
            Unk7F05680C(&mView, (ACamera *)pCamera);
            Unk7F2B2580(m_pUnk8, 0);
            Unk7F05633C(a_fDeltaTime);
        }
    }
    if (m_bUnk50 != 0) {
        TBOOL bGUI = TTRUE;
        if (TUnk801956D8::ms_pSingleton == TNULL)
            bGUI = TFALSE;
        if (bGUI) {
            Unk7F0566D0(0, a_fDeltaTime);
            if (iMovie == 0)
                Unk7F056808(a_fDeltaTime);
            TBOOL bUnk = TTRUE;
            if (*(TINT *)((TUINT8 *)TUnk801956D8::ms_pSingleton->m_pUnk4 + 0x144) == 0)
                bUnk = TFALSE;
            if (bUnk)
                Unk7F0566D0(1, a_fDeltaTime);
        }
        Unk7F2BA864(lbl_80196140);
    }
    pRenderer->Unk07();
}

extern const TFLOAT lbl_8004F1B0 __asm__("lbl_8004F1B0");
extern TObject *lbl_80195888 __asm__("lbl_80195888");
void Unk7F060400() __asm__("Unk7F060400__12TUnk7F05EF50");

template <class T>
static inline void DestroyShader(T *a_pShader)
{
    a_pShader->Invalidate();
    a_pShader->OnDestroy();
    delete a_pShader;
}

// Frees everything the render manager owns: the viewports, the camera
// object, the model loader, the keyframe library manager and the shaders.
void TUnk7F055728::Shutdown()
{
    TFree(m_pUnk48);
    if (m_pUnk4C)
        delete m_pUnk4C;
    m_pUnk4C = TNULL;
    if (m_pUnk8)
        delete m_pUnk8;
    if (m_pUnkC)
        delete m_pUnkC;
    if (m_pUnk10)
        delete m_pUnk10;
    Unk7F060400();
    if (lbl_80195888)
        delete lbl_80195888;
    if (AKeyFrameLibraryManager::ms_pSingleton)
        delete AKeyFrameLibraryManager::ms_pSingleton;
    DestroyShader(AWorldShader::ms_pSingleton);
    DestroyShader(ASkinShader::ms_pSingleton);
    DestroyShader(AFXShader::ms_pSingleton);
    DestroyShader(AStaticInstanceShader::ms_pSingleton);
    DestroyShader(ASysShader::ms_pSingleton);
    DestroyShader(ASpriteShader::ms_pSingleton);
}

// What the GUI manager's render objects expose here (AGUIRenderObject.h
// itself can't be included: ProDG stops silently on it in this unit).
class AGUIRenderObject {
public:
    TViewport *Unk7F0351C4() __asm__("Unk7F0351C4__16AGUIRenderObject");
};

class TUnk7F03534C {
public:
    void Unk7F03534C(AGUIRenderObject *a_pUnk4) __asm__("Unk7F03534C__12TUnk7F03534CP16AGUIRenderObject");
    TUINT8 m_aUnk00[8];
};

void Unk7F03535C(TUnk7F03534C *a_pThis, TViewport *a_pViewport) __asm__("Unk7F03535C__12TUnk7F03534C");
void Unk7F0353A8(TUnk7F03534C *a_pThis, TViewport *a_pViewport) __asm__("Unk7F0353A8__12TUnk7F03534C");
void Unk7F03540C(TUnk7F03534C *a_pThis, TViewport *a_pViewport) __asm__("Unk7F03540C__12TUnk7F03534C");

// Draws one of the GUI manager's render objects (a_iIndex picks it).
void TUnk7F055728::Unk7F0566D0(TINT a_iIndex, TFLOAT)
{
    AGUIRenderObject **ppObjects = (AGUIRenderObject **)((TUINT8 *)TUnk801956D8::ms_pSingleton + 0xC4);
    AGUIRenderObject *pObject = ppObjects[a_iIndex];
    TViewport *pViewport = pObject->Unk7F0351C4();
    TRenderInterface *pRenderer = TRenderInterface::ms_pSingleton;
    TRenderContext *pOld = pRenderer->GetCurrentContext();
    pRenderer->SetCurrentContext(pViewport->m_pRenderCtx);
    TVector4 &rAmbient = pViewport->m_pRenderCtx->m_AmbientColor;
    rAmbient.x = 1.0f;
    rAmbient.w = 0.0f;
    rAmbient.z = 1.0f;
    rAmbient.y = 1.0f;
    pViewport->Begin();
    TUnk7F03534C oUnk;
    oUnk.Unk7F03534C(pObject);
    Unk7F03535C(&oUnk, pViewport);
    Unk7F0353A8(&oUnk, pViewport);
    Unk7F03540C(&oUnk, pViewport);
    pViewport->End();
    pRenderer->BeginEndSceneHAL();
    pRenderer->SetCurrentContext(pOld);
}

void Unk7F1D8CD0(void *a_pThis) __asm__("Unk7F1D8CD0__12TUnk80195D30");
void Unk7F05FE2C(TUnk7F05EF50 *a_pThis) __asm__("Unk7F05FE2C__12TUnk7F05EF50");
void Unk7F21F6E0(void *a_pThis) __asm__("Unk7F21F6E0__12TUnk7F21D4E8");
void Unk7F05A07C(TUnk80195870 *a_pThis) __asm__("fn_7F05A07C");
void Unk7F0587AC(TUnk7F057970 *a_pThis) __asm__("fn_7F0587AC");
extern void *lbl_80195D30 __asm__("lbl_80195D30");
extern void *lbl_80195DF0 __asm__("lbl_80195DF0");
extern TINT lbl_8019585C __asm__("lbl_8019585C");

// Renders the world through the camera object into the main viewport:
// sets the camera and the fog up, then lets the managers draw.
void TUnk7F055728::Unk7F05633C(TFLOAT a_fDeltaTime)
{
    Unk7F2B2580(m_pUnk8, 1);
    if (g_oTheApp.m_unk78 == 0) {
        TINT iData;
        m_oEmitter.Throw(&iData);
        Unk7F05FD70(lbl_801958A0, a_fDeltaTime);
    }
    TRenderInterface *pRenderer = TRenderInterface::ms_pSingleton;
    TViewport *pViewport = m_pUnk8;
    TCameraObject *pCamera = m_pUnkC;
    TMatrixStack *pStack = &pRenderer->m_oMatrixStack;
    TRenderContext *pOld = pRenderer->GetCurrentContext();
    pRenderer->SetCurrentContext(pViewport->m_pRenderCtx);
    pStack->Unk7F055528();
    pStack->Top().Identity();
    pViewport->Begin();
    pCamera->Render();
    pStack->Unk7F055548(pViewport->m_pRenderCtx->m_oWorldViewMatrix);
    TCameraObject *pOldCamera = pViewport->m_pRenderCtx->m_pCamera;
    pViewport->m_pRenderCtx->m_pCamera = pCamera;
    TINT iUnk74 = g_oTheApp.m_unk74;
    TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    pContext->SetModelViewMatrix(pContext->m_oWorldViewMatrix);
    TPlane aPlanes[6];
    pContext->GetWorldPlanes(aPlanes, 6);
    TUnk7F01FCE8::ms_pSingleton->GetUnk4()->SetViewPlanes(aPlanes, 6);
    if (iUnk74 != 0) {
        TUnk80195864 *pLight = lbl_80195864;
        TINT iR = pLight->m_aucUnk18[0];
        TINT iG = pLight->m_aucUnk18[1];
        TINT iB = pLight->m_aucUnk18[2];
        TVector4 &rFog = pContext->m_FogColor;
        rFog.x = (TFLOAT)iR * (1.0f / 255.0f);
        rFog.w = 0.0f;
        rFog.y = (TFLOAT)iG * (1.0f / 255.0f);
        rFog.z = (TFLOAT)iB * (1.0f / 255.0f);
        pContext->SetFogDistance(m_fUnk14 * pLight->m_fUnk10, m_fUnk14 * pLight->m_fUnk14);
        TBOOL bFog = TTRUE;
        if (pLight->m_ucUnk30 == 0)
            bFog = TFALSE;
        if (bFog)
            pContext->m_eFlags |= TRenderContext::FLAG_FOG;
        else
            pContext->m_eFlags &= ~TRenderContext::FLAG_FOG;
        TBOOL bSeq = TTRUE;
        if (ASSeqController::ms_pSingleton == TNULL)
            bSeq = TFALSE;
        if (bSeq && ASSeqController::ms_pSingleton->m_iUnk7C != 0)
            pContext->SetFogDistance(m_fUnk14 * ASSeqController::ms_pSingleton->m_fUnk80,
                                     m_fUnk14 * ASSeqController::ms_pSingleton->m_fUnk84);
        m_pUnk8->SetBackgroundColor(pLight->m_aucSource1[0], pLight->m_aucSource1[1], pLight->m_aucSource1[2], 0x80);
        Unk7F055888();
        TBOOL bUnk1 = TTRUE;
        if (TUnk80195C20::ms_pSingleton == TNULL)
            bUnk1 = TFALSE;
        if (bUnk1)
            TUnk80195C20::ms_pSingleton->Unk7F16D528();
        TBOOL bUnk2 = TTRUE;
        if (lbl_80195D30 == TNULL)
            bUnk2 = TFALSE;
        if (bUnk2)
            Unk7F1D8CD0(lbl_80195D30);
        Unk7F05FE2C(lbl_801958A0);
        TBOOL bModels = TTRUE;
        if (TUnk80195870::ms_pSingleton == TNULL)
            bModels = TFALSE;
        if (bModels)
            Unk7F05A07C(TUnk80195870::ms_pSingleton);
        ATerrainInterface::ms_pSingleton->Unk7F046804();
        if (m_pUnk4C != TNULL && lbl_80195864->m_ucUnk31 != 0) {
            m_pUnk4C->Unk7F0592D4(a_fDeltaTime);
            Unk7F0587AC(m_pUnk4C);
        }
    }
    if (lbl_8019585C == 0) {
        TBOOL bTerrain = TTRUE;
        if (ATerrainInterface::ms_pSingleton == TNULL)
            bTerrain = TFALSE;
        if (bTerrain == TTRUE)
            ATerrainInterface::ms_pSingleton->Unk7F046804();
    }
    Unk7F21F6E0(lbl_80195DF0);
    pViewport->m_pRenderCtx->m_pCamera = pOldCamera;
    pStack->Pop();
    pViewport->End();
    pRenderer->BeginEndSceneHAL();
    m_pUnk10->Begin();
    m_pUnk10->End();
    pRenderer->SetCurrentContext(pOld);
}

// The second viewport (the GUI's): the 0x540-byte object made by fn_7F0613D4.
class TUnk7F0613D4 : public TViewport {
public:
    TUnk7F0613D4() __asm__("fn_7F0613D4");
    TUINT8 m_aUnk440[0x100];
};

extern const TFLOAT lbl_80197CAC __asm__("lbl_80197CAC");
extern const TFLOAT lbl_80197CB0 __asm__("lbl_80197CB0");

// Makes the two viewports and the camera object.
void TUnk7F055728::Unk7F05724C()
{
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    m_pUnk8 = new TViewport(TTRUE);
    m_pUnk8->SetX(0.0f);
    m_pUnk8->SetY(0.0f);
    m_pUnk8->SetWidth((TFLOAT)((TINT *)pMode)[0]);
    m_pUnk8->SetHeight((TFLOAT)((TINT *)pMode)[1]);
    TFLOAT fMinZ = lbl_80197CB0;
    m_pUnk8->SetMinZ(fMinZ);
    TFLOAT fMaxZ = lbl_80197CAC;
    m_pUnk8->SetMaxZ(fMaxZ);
    m_pUnk8->AllowBackgroundClear(TTRUE);
    m_pUnk8->AllowDepthClear(TTRUE);
    m_pUnk8->SetBackgroundColor(lbl_80195864->m_aucSource1[0], lbl_80195864->m_aucSource1[1],
                                lbl_80195864->m_aucSource1[2], lbl_80195864->m_aucSource1[3]);
    m_pUnk8->m_aUnk18 = TTRUE;
    m_pUnk8->EnableDefaultBeginRender(TTRUE);
    m_pUnkC = new TCameraObject;
    m_pUnk10 = new TUnk7F0613D4;
    m_pUnk10->SetX(0.0f);
    m_pUnk10->SetY(0.0f);
    m_pUnk10->SetWidth((TFLOAT)((TINT *)pMode)[0]);
    m_pUnk10->SetHeight((TFLOAT)((TINT *)pMode)[1]);
    m_pUnk10->SetMinZ(fMinZ);
    m_pUnk10->SetMaxZ(fMaxZ);
    m_pUnk10->AllowBackgroundClear(TFALSE);
    m_pUnk10->AllowDepthClear(TFALSE);
    m_pUnk10->m_aUnk18 = TTRUE;
    m_pUnk10->EnableDefaultBeginRender(TTRUE);
}

// Hands the lighting object's sun direction and colour to the renderer.
void TUnk7F055728::Unk7F057650()
{
    TMatrix44 mDirection = TMatrix44::ZERO;
    TMatrix44 mColour = TMatrix44::ZERO;
    TRenderInterface *pRenderer = TRenderInterface::ms_pSingleton;
    TVector4 vDirection(lbl_80195864->m_vNormal.x, lbl_80195864->m_vNormal.y, lbl_80195864->m_vNormal.z, 0.0f);
    vDirection.Normalise();
    mDirection.AsBasisVector4(BASISVECTOR_RIGHT) = vDirection;
    pRenderer->SetLightDirectionMatrix(mDirection);
    TVector4 vColour((TFLOAT)(TINT)lbl_80195864->m_aucDest0[0] * (1.0f / 255.0f),
                     (TFLOAT)(TINT)lbl_80195864->m_aucDest0[1] * (1.0f / 255.0f),
                     (TFLOAT)(TINT)lbl_80195864->m_aucDest0[2] * (1.0f / 255.0f), 0.0f);
    mColour.AsBasisVector4(BASISVECTOR_RIGHT) = vColour;
    pRenderer->SetLightColourMatrix(mColour);
}

extern TTRB *lbl_80195860 __asm__("lbl_80195860");

// Loads the level's lighting file (its "Main" symbol is the lighting
// object) and applies it; if the load fails the file is dropped again.
void TUnk7F055728::Unk7F0574E4(const TCHAR *a_szPath)
{
    Unk7F0578B0();
    lbl_80195860 = new TTRB;
    if (lbl_80195860->Load(a_szPath, 0) != 0) {
        if (lbl_80195860)
            delete lbl_80195860;
        lbl_80195860 = TNULL;
        Unk7F057580();
        return;
    }
    lbl_80195864 = (TUnk80195864 *)lbl_80195860->GetSymbolAddress("Main");
    Unk7F057580();
}

// Drops the lighting file and points the lighting object at the defaults.
void TUnk7F055728::Unk7F0578B0()
{
    if (lbl_80195860)
        delete lbl_80195860;
    lbl_80195860 = TNULL;
    lbl_80195864 = (TUnk80195864 *)lbl_800B7FA0;
}

// The sky's constructor: the four sky texture names and its default state.
TUnk7F057970::TUnk7F057970() : m_iUnk00(0), m_iUnk04(0), m_ppUnk120(TNULL)
{
    m_iUnk19C = 1;
    m_iUnk198 = 0;
    m_fUnk10 = 0.0f;
    m_pUnk18C = TNULL;
    m_pUnk1A0 = TNULL;
    m_pUnk1A4 = TNULL;
    m_iUnk08 = 0;
    m_iUnk0C = 0;
    m_iUnk1C = 0;
    m_iUnk18 = 0;
    m_fUnk14 = 0.0f;
    m_oUnk20.Set(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    m_oUnk60 = m_oUnk20;
    m_oUnkA0 = m_oUnk60;
    m_oUnkE0 = m_oUnkA0;
    for (TINT i = 0; i < 4; i++) {
        m_apUnk13C[i] = TNULL;
        m_aiUnk14C[i] = 0;
        m_apUnk12C[i] = TNULL;
    }
    m_astrSky[0] = "data/sky/skysunny.ppm";
    m_astrSky[1] = "data/sky/skylrain.ppm";
    m_astrSky[2] = "data/sky/skyhrain.ppm";
    m_astrSky[3] = "data/sky/skyheat.ppm";
}


// Frees the sky's resources.
TUnk7F057970::~TUnk7F057970()
{
    Unk7F0593E4();
    TResource *pResource = m_pUnk124;
    pResource->Validate();
    pResource->OnDestroy();
    delete pResource;
    if (m_ppUnk120)
        TFree(m_ppUnk120);
    if (m_pUnk18C)
        TFree(m_pUnk18C);
    ASysMaterial *pShader = m_pUnk128;
    pShader->OnDestroy();
    delete pShader;
    for (TINT i = 0; i < 4; i++) {
        if (m_apUnk13C[i] != TNULL) {
            m_apUnk13C[i]->m_iUnk18--;
            m_apUnk13C[i] = TNULL;
        }
    }
    for (TINT i = 0; i < 4; i++) {
        if (m_apUnk12C[i] != TNULL) {
            m_apUnk12C[i]->OnDestroy();
            delete m_apUnk12C[i];
        }
    }
    if (m_pUnk1A0)
        delete m_pUnk1A0;
    m_pUnk1A4 = TNULL;
    m_pUnk1A0 = TNULL;
}

// Frees the resources listed at 0x120.
void TUnk7F057970::Unk7F0593E4()
{
    for (TUINT i = 0; i < (TUINT)m_iUnk00; i++) {
        TResource *pResource = m_ppUnk120[i];
        if (pResource != TNULL) {
            pResource->Validate();
            pResource->OnDestroy();
            delete pResource;
            m_ppUnk120[i] = TNULL;
        }
    }
}

void Unk7F05F410(TUnk7F05EF50 *a_pManager, TINT a_iKey) __asm__("Unk7F05F410__12TUnk7F05EF50P14AModelInstance");

TUnk80195870::TUnk80195870() {}

TUnk80195870::~TUnk80195870()
{
    Unk7F059E74();
    Unk7F05A22C();
    m_oList328.Clear();
    m_oList4.Clear();
}

// Finds the slot with a key (or TNULL).
// The model an instance draws.
static inline TModel *ModelOf(AModelInstance *a_pInstance)
{
    return ((TUnk7F2A40E0 *)a_pInstance->m_pUnk04)->m_pModelInstance->m_pModel;
}

// The signed distance of a point from a plane (as a vector: normal, then
// distance).
static inline TFLOAT PlaneDistance(const TVector4 &a_rPlane, const TVector4 &a_rPoint)
{
    return a_rPlane.x * a_rPoint.x + a_rPlane.y * a_rPoint.y + a_rPlane.z * a_rPoint.z - a_rPlane.w;
}

// Marks each placed model visible (0x54) when its first LOD's bounding
// sphere (turned from the model's z-up frame), placed at the item's
// position, is inside every plane.
void TUnk80195870::Unk7F05A320(const TPlane *a_pPlanes, TINT a_iNumPlanes)
{
    TVector4 vCentre;
    T2SList<TUnk80195870Item>::Iterator it = m_oList328.Begin();
    T2SList<TUnk80195870Item>::Iterator end = m_oList328.End();
    TVector4 vSphere;
    for (; it != end; it++) {
        TUnk80195870Item *pItem = it;
        vCentre = pItem->m_oMatrix.GetTranslation();
        vSphere = *(TVector4 *)ModelOf((AModelInstance *)pItem->m_iKey)->m_LODs[0].m_aBoundingSphere;
        TFLOAT fY = vSphere.y;
        vSphere.y = -vSphere.z;
        vSphere.z = fY;
        vCentre.Add(vSphere);
        vCentre.w = 1.0f;
        TBOOL bVisible = TTRUE;
        for (TINT i = 0; i < a_iNumPlanes; i++) {
            if (PlaneDistance(a_pPlanes[i].AsVector4(), vCentre) < -vSphere.w) {
                bVisible = TFALSE;
                break;
            }
        }
        pItem->m_iUnk54 = bVisible;
    }
}

TUnk80195870Entry *TUnk80195870::Unk7F05A2F0(TINT a_iKey)
{
    for (TINT i = 0; i < 100; i++) {
        if (m_aEntries[i].m_iKey == a_iKey)
            return &m_aEntries[i];
    }
    return TNULL;
}

// Lets go of every item's slot, then deletes the items.
void TUnk80195870::Unk7F059E74()
{
    TUnk80195870 *pSingleton = ms_pSingleton;
    T2GenericSList::Node *pNode = pSingleton->m_oList328.Begin();
    while (pNode != pSingleton->m_oList328.End()) {
        TUnk80195870Item *pItem = (TUnk80195870Item *)pNode;
        TUnk80195870Entry *pEntry = pSingleton->Unk7F05A2F0(pItem->m_iKey);
        if (--pEntry->m_sUsers == 0) {
            Unk7F05F410(lbl_801958A0, pEntry->m_iKey);
            pEntry->m_iKey = 0;
        }
        pItem->m_iKey = 0;
        pNode = pNode->Next();
    }
    while (m_oList328.Begin() != m_oList328.End()) {
        TUnk80195870Item *pItem = (TUnk80195870Item *)m_oList328.PopFront();
        if (pItem)
            delete pItem;
    }
}

// The loop over the slots' (empty) destructors.
void TUnk80195870::Unk7F05A22C()
{
    for (TINT i = 0; i < 100; i++)
        m_aEntries[i].~TUnk80195870Entry();
}

TFLOAT Unk7F312390(TFLOAT a_fAngle) __asm__("fn_7F312390");
TFLOAT Unk7F312518(TFLOAT a_fAngle) __asm__("fn_7F312518");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

// Loads the sky file, builds the dome's vertices, makes the materials and
// looks up the two sky textures.
void TUnk7F057970::Init(const TCHAR *a_szPath)
{
    m_pUnk1A0 = new TTRB;
    if (m_pUnk1A0->Load(a_szPath, 0) != 0) {
        if (m_pUnk1A0)
            delete m_pUnk1A0;
        m_pUnk1A0 = TNULL;
        return;
    }
    m_pUnk1A4 = (TUnk7F057970File *)m_pUnk1A0->GetSymbolAddress("Main");
    TUINT8 ucRows = m_pUnk1A4->m_ucUnk11;
    m_iUnk08 = ucRows;
    m_iUnk0C = m_pUnk1A4->m_ucUnk10;
    TINT iCount = ucRows * m_pUnk1A4->m_ucUnk10;
    m_fUnk10 = m_pUnk1A4->m_fUnk0C;
    m_fUnk14 = m_pUnk1A4->m_fUnk08;
    m_pUnk18C = new TVector3[iCount];
    TINT iVertex = 0;
    TFLOAT fStep = lbl_801984D0 / (TFLOAT)m_iUnk0C;
    for (TINT iRow = 0; iRow < m_iUnk08; iRow++) {
        TFLOAT fRow = (TFLOAT)(iRow - 1) / (TFLOAT)(m_iUnk08 - 2);
        TFLOAT fHeight = fRow * m_fUnk10;
        if (iRow == 0)
            fHeight = -35.0f;
        TFLOAT fRadius = Unk7F312390(fRow * lbl_801984CC) * m_fUnk14;
        TFLOAT fAngle = 0.0f;
        for (TINT iColumn = 0; iColumn < m_iUnk0C; iColumn++) {
            TFLOAT fThis = fAngle;
            m_pUnk18C[iVertex].x = Unk7F312518(fAngle) * fRadius;
            fAngle += fStep;
            m_pUnk18C[iVertex].y = Unk7F312390(fThis) * fRadius;
            m_pUnk18C[iVertex].z = fHeight;
            iVertex++;
        }
    }
    ASysShader *pShader = ASysShader::ms_pSingleton;
    m_pUnk128 = pShader->CreateMaterial(TNULL);
    m_pUnk128->SetBlendMode(6);
    m_pUnk128->SetFlags(1, 1);
    m_pUnk128->m_iNumTex = 0;
    m_iUnk04 = 1;
    m_iUnk00 = 1;
    m_ppUnk120 = (TResource **)TMalloc(4, TNULL, TNULL, -1);
    for (TUINT i = 0; i < (TUINT)m_iUnk00; i++)
        m_ppUnk120[i] = TNULL;
    for (TINT i = 0; i < 4; i++) {
        m_apUnk12C[i] = pShader->CreateMaterial(TNULL);
        m_apUnk12C[i]->SetBlendMode(5);
        m_apUnk12C[i]->SetFlags(1, 1);
        m_apUnk12C[i]->m_iNumTex = 0;
    }
    for (TINT i = 0; i < m_iUnk00; i++)
        m_ppUnk120[i] = TNULL;
    Unk7F059A40();
    Unk7F05949C();
    m_iUnk1C = 0;
    m_iUnk18 = 2;
    TUnk7F05A498 *pTextures = TUnk7F05A498::ms_pSingleton;
    TString8 oName(m_pUnk1A4->m_szName0, TNULL);
    oName.Concat(".tga", -1);
    m_apUnk13C[2] = pTextures->Unk7F05A510(oName);
    m_apUnk13C[2]->m_iUnk18++;
    m_aiUnk14C[2] = (TINT)m_apUnk13C[2]->m_pTexture;
    TString8 oName2(m_pUnk1A4->m_szName1, TNULL);
    oName2.Concat(".tga", -1);
    m_apUnk13C[0] = pTextures->Unk7F05A510(oName2);
    m_apUnk13C[0]->m_iUnk18++;
    m_aiUnk14C[0] = (TINT)m_apUnk13C[2]->m_pTexture;
    m_apUnk12C[1]->m_pTextures[0] = (TTexture *)m_aiUnk14C[2];
    m_apUnk12C[0]->m_pTextures[0] = (TTexture *)m_aiUnk14C[0];
    m_apUnk12C[1]->m_iNumTex = 1;
    m_apUnk12C[0]->m_iNumTex = 1;
    TVector4 aColours[8];
    for (TINT i = 0; i < 8; i++) {
        aColours[i].Set((TFLOAT)m_pUnk1A4->m_aucColours[i][0], (TFLOAT)m_pUnk1A4->m_aucColours[i][1],
                        (TFLOAT)m_pUnk1A4->m_aucColours[i][2], (TFLOAT)m_pUnk1A4->m_aucColours[i][3]);
        aColours[i].Divide(255.0f);
    }
    Unk7F059058(0.0f, (const TMatrix44 *)&aColours[0], (const TMatrix44 *)&aColours[4], 0);
}

// Advances the sky's blend between two states; when it is done the
// current state becomes the target.
TBOOL TUnk7F057970::Unk7F0592D4(TFLOAT a_fDeltaTime)
{
    if (m_iUnk198 != 0) {
        m_fUnk194 = m_fUnk194 + a_fDeltaTime;
        if (!(m_fUnk194 < m_fUnk190)) {
            m_iUnk198 = 0;
            m_oUnk20 = m_oUnkA0;
            m_oUnk60 = m_oUnkE0;
        }
    }
    return TTRUE;
}

// Makes the dome's mesh (the first resource).
void TUnk7F057970::Unk7F05949C()
{
    TUINT16 uiVertices = m_iUnk08 * m_iUnk0C;
    // Each row but the last adds two indices per column.
    TINT iPerRow = (m_iUnk08 - 1) * 2;
    TUINT16 uiIndices = m_iUnk08 * 4 + m_iUnk0C * iPerRow - 4;
    ASysMesh *pMesh = ASysShader::ms_pSingleton->CreateMesh(TNULL);
    m_ppUnk120[0] = (TResource *)pMesh;
    pMesh = (ASysMesh *)m_ppUnk120[0];
    if (pMesh != TNULL)
        pMesh->CreatePools((ASysMesh::FLAGS)0x52, uiVertices, uiIndices);
}

// Makes the second mesh, which uses the first material.
void TUnk7F057970::Unk7F059A40()
{
    TUINT16 uiVertices = m_iUnk08 * m_iUnk0C;
    TINT iPerRow = (m_iUnk08 - 1) * 2;
    TUINT16 uiIndices = m_iUnk08 * 4 + m_iUnk0C * iPerRow - 4;
    ASysMesh *pMesh = ASysShader::ms_pSingleton->CreateMesh(TNULL);
    m_pUnk124 = (TResource *)pMesh;
    if (pMesh != TNULL) {
        if (pMesh->CreatePools((ASysMesh::FLAGS)0x64, uiVertices, uiIndices) == 1)
            ((ASysMesh *)m_pUnk124)->m_pMaterial = m_apUnk12C[0];
    }
}

// A model manager list item for a model with the given matrix.
TUnk80195870Item::TUnk80195870Item(const TCHAR *a_szName, const TMatrix44 &a_rMatrix)
{
    m_oMatrix = a_rMatrix;
    TUnk80195870 *pManager = TUnk80195870::ms_pSingleton;
    m_iUnk54 = 0;
    TUnk80195870Entry *pEntry = pManager->Unk7F05A23C(TString8(a_szName, TNULL));
    pEntry->m_sUsers++;
    pManager->m_oList328.PushBack(this);
    m_iKey = pEntry->m_iKey;
}

void Unk7F0578F4(TMatrix44 *a_pOut, const TMatrix44 *a_pStart, const TMatrix44 *a_pFinish, TFLOAT a_fT) __asm__("fn_7F0578F4");

// Starts a blend to two new colour matrices over a_fTime seconds.
void TUnk7F057970::Unk7F059058(TFLOAT a_fTime, const TMatrix44 *a_pTarget0, const TMatrix44 *a_pTarget1, TINT a_iState)
{
    if (m_iUnk198 != 0) {
        TFLOAT fT = m_fUnk194 / m_fUnk190;
        Unk7F0578F4(&m_oUnk20, &m_oUnk20, &m_oUnkA0, fT);
        Unk7F0578F4(&m_oUnk60, &m_oUnk60, &m_oUnkE0, fT);
    }
    m_fUnk190 = a_fTime;
    m_fUnk194 = 0.0f;
    m_oUnkA0 = *a_pTarget0;
    m_oUnkE0 = *a_pTarget1;
    m_iUnk198 = 1;
    m_iUnk18 = m_iUnk1C;
    m_iUnk1C = a_iState;
    m_iUnk19C = 1;
    if (!(m_fUnk194 < m_fUnk190)) {
        m_iUnk198 = 0;
        m_oUnk20 = m_oUnkA0;
        m_oUnk60 = m_oUnkE0;
    }
}

// Fills the dome's mesh: positions from the vertex table, a colour per
// vertex blended from the four colour rows (by the vertex's height and its
// column), texture coordinates and the triangle strip's indices.
inline void TUnk7F057970::FillDome(const TVector4 *a_pRow0, const TVector4 *a_pRow1, const TVector4 *a_pRow2,
                            const TVector4 *a_pRow3)
{
    TUINT uiColumns = m_iUnk0C;
    TINT iRows = m_iUnk08;
    TFLOAT fHeightScale = 1.0f / m_fUnk10;
    TUINT16 uiVertices = iRows * uiColumns;
    TUINT16 uiIndices = iRows * 4 + uiColumns * ((iRows - 1) * 2) - 4;
    TFLOAT fColumnScale = 1.0f / (TFLOAT)(TINT)uiColumns;
    ASysMesh *pMesh = (ASysMesh *)m_pUnk124;
    ASysMesh::LockBuffer oLock;
    oLock.VertexLock.uiNumStreams = 0;
    oLock.VertexLock.uiOffset = 0;
    for (TINT i = 0; i < 8; i++)
        oLock.VertexLock.apStreams[i] = TNULL;
    oLock.IndexLock.uiOffset = 0;
    oLock.IndexLock.pBuffer = TNULL;
    pMesh->Lock(oLock);
    TVector3 *pPositions = (TVector3 *)oLock.VertexLock.apStreams[0];
    TUINT32 *pColours = (TUINT32 *)oLock.VertexLock.apStreams[1];
    TVector2 *pUVs = (TVector2 *)oLock.VertexLock.apStreams[2];
    TUINT16 *pIndices = oLock.IndexLock.pBuffer;
    for (TINT iVertex = 0; iVertex < uiVertices; iVertex++) {
        pPositions[iVertex] = m_pUnk18C[iVertex];
        TFLOAT fHeight = 0.0f;
        if (m_pUnk18C[iVertex].z >= 0.0f)
            fHeight = m_pUnk18C[iVertex].z;
        TFLOAT fBlend = fHeight / m_fUnk10;
        TUINT uiHalf = m_iUnk0C >> 1;
        TUINT uiColumn = iVertex % m_iUnk0C;
        if (uiColumn > uiHalf)
            uiColumn = uiHalf - (iVertex % uiHalf);
        TFLOAT fColumnBlend = (TFLOAT)(TINT)uiColumn / (TFLOAT)(TINT)uiHalf;
        TVector4 vLow, vHigh, vColour;
        vLow.Lerp4(*a_pRow0, *a_pRow2, fColumnBlend);
        vHigh.Lerp4(*a_pRow1, *a_pRow3, fColumnBlend);
        vColour.Lerp4(vLow, vHigh, fBlend);
        pColours[iVertex] = ((TINT)(vColour.x * 255.0f) << 24) | ((TINT)(vColour.y * 255.0f) << 16) |
                            ((TINT)(vColour.z * 255.0f) << 8) | 0xFF;
        TFLOAT fV = 1.0f - m_pUnk18C[iVertex].z * fHeightScale;
        TFLOAT fU = (TFLOAT)(TINT)(iVertex % (m_iUnk0C + 1)) * fColumnScale - 0.00390625f;
        TMath::Clip(fV, 0.005859375f, 0.994140625f);
        pUVs[iVertex].x = fU;
        pUVs[iVertex].y = fV;
    }
    TINT iIndex = 0;
    for (TINT iRow = 0; iRow < m_iUnk08 - 1; iRow++) {
        pIndices[iIndex++] = m_iUnk0C * iRow;
        pIndices[iIndex++] = m_iUnk0C * iRow;
        pIndices[iIndex++] = m_iUnk0C * iRow;
        for (TINT iColumn = 0; iColumn < m_iUnk0C; iColumn++) {
            pIndices[iIndex++] = iColumn + m_iUnk0C * iRow;
            pIndices[iIndex++] = iColumn + m_iUnk0C * (iRow + 1);
        }
        pIndices[iIndex++] = m_iUnk0C * iRow;
        pIndices[iIndex++] = m_iUnk0C * (iRow + 1);
        pIndices[iIndex++] = m_iUnk0C * (iRow + 1);
    }
    pMesh->Unlock(uiVertices, uiIndices);
    pMesh->Validate();
    pMesh->Render();
}

// Rebuilds the dome with colours from the given rows and a material.
void TUnk7F057970::Unk7F058B70(const TVector4 *a_pRow0, const TVector4 *a_pRow1, const TVector4 *a_pRow2,
                               const TVector4 *a_pRow3, TINT a_iMaterial)
{
    if (a_iMaterial < 0)
        ((ASysMesh *)m_pUnk124)->m_pMaterial = m_pUnk128;
    else
        ((ASysMesh *)m_pUnk124)->m_pMaterial = m_apUnk12C[a_iMaterial];
    FillDome(a_pRow0, a_pRow1, a_pRow2, a_pRow3);
}

// Sets one of the sky's materials up and rebuilds the dome with the
// current colours (0xA0).
void TUnk7F057970::Unk7F05954C(TINT a_iMaterial)
{
    ASysMaterial *pMaterial = m_apUnk12C[a_iMaterial];
    pMaterial->SetBlendMode(5);
    pMaterial->m_iNumTex = 1;
    pMaterial->m_pTextures[0] = (TTexture *)m_aiUnk14C[a_iMaterial];
    ((ASysMesh *)m_ppUnk120[0])->m_pMaterial = pMaterial;
    FillDome(&m_oUnkA0.AsBasisVector4(BASISVECTOR_RIGHT), &m_oUnkA0.AsBasisVector4(BASISVECTOR_UP),
             &m_oUnkA0.AsBasisVector4(BASISVECTOR_FORWARD), &m_oUnkA0.AsBasisVector4(BASISVECTOR_TRANSLATION));
}

// Draws the sky around the camera: the model-view matrix without its
// translation, turned to the sky's axes.
void TUnk7F057970::Unk7F0587AC()
{
    TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TMatrix44 mSaved = pContext->m_oModelViewMatrix;
    TBOOL bFog = TTRUE;
    if (!(pContext->m_eFlags & TRenderContext::FLAG_FOG))
        bFog = TFALSE;
    TMatrix44 mTurn;
    mTurn.Set(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    TMatrix44 mView = mSaved;
    mView.GetTranslation().Set(0.0f, 0.0f, 0.0f, 1.0f);
    TMatrix44 mResult;
    mResult.Multiply(mView, mTurn);
    pContext->SetModelViewMatrix(mResult);
    pContext->m_eFlags &= ~TRenderContext::FLAG_FOG;
    if (m_iUnk198 != 0) {
        TFLOAT fT = m_fUnk194 / m_fUnk190;
        TMatrix44 mA, mB;
        Unk7F0578F4(&mA, &m_oUnk20, &m_oUnkA0, fT);
        Unk7F0578F4(&mB, &m_oUnk60, &m_oUnkE0, fT);
        Unk7F058B70(&mA.AsBasisVector4(BASISVECTOR_RIGHT), &mB.AsBasisVector4(BASISVECTOR_RIGHT),
                    &mA.AsBasisVector4(BASISVECTOR_FORWARD), &mB.AsBasisVector4(BASISVECTOR_FORWARD), m_iUnk18);
    } else {
        if (m_iUnk19C != 0) {
            Unk7F05954C(m_iUnk1C);
            m_iUnk19C = 0;
        }
        for (TUINT i = 0; i < (TUINT)m_iUnk04; i++) {
            ASysMesh *pMesh = (ASysMesh *)m_ppUnk120[i];
            if (pMesh != TNULL) {
                pMesh->m_pMaterial = m_pUnk128;
                pMesh->Render();
            }
        }
        Unk7F058B70(&m_oUnk60.AsBasisVector4(BASISVECTOR_RIGHT), &m_oUnk60.AsBasisVector4(BASISVECTOR_UP),
                    &m_oUnk60.AsBasisVector4(BASISVECTOR_FORWARD), &m_oUnk60.AsBasisVector4(BASISVECTOR_TRANSLATION),
                    m_iUnk1C);
    }
    pContext->SetModelViewMatrix(mSaved);
    if (bFog)
        pContext->m_eFlags |= TRenderContext::FLAG_FOG;
    else
        pContext->m_eFlags &= ~TRenderContext::FLAG_FOG;
}

// Finds the slot of the model with the given name, or takes a free slot and
// loads the model into it.
TUnk80195870Entry *TUnk80195870::Unk7F05A23C(const TString8 &a_rName)
{
    TINT iFree = -1;
    for (TINT i = 0; i < 100; i++) {
        if (m_aEntries[i].m_iKey != 0) {
            if (((AModelInstance *)m_aEntries[i].m_iKey)->Unk7F05BBD0()->CompareNoCase(a_rName, -1) == 0)
                return &m_aEntries[i];
        } else if (iFree == -1) {
            iFree = i;
        }
    }
    TUnk80195870Entry *pEntries = m_aEntries;
    TUnk80195870Entry *pEntry = &pEntries[iFree];
    pEntry->m_iKey = (TINT)TUnk801958A0::ms_pSingleton->Unk7F05F25C(a_rName);
    return pEntry;
}

// Registers a mesh under the model of the given name.
TBOOL TUnk80195870::Unk7F059F60(const TString8 *a_pName, TUnk7F059C10 *a_pNode)
{
    TUnk80195870Entry *pEntry = Unk7F05A23C(*a_pName);
    pEntry->m_sUsers++;
    m_oList4.PushBack((T2GenericSList::Node *)a_pNode);
    a_pNode->m_pUnk2C = (AModelInstance *)pEntry->m_iKey;
    return TTRUE;
}

// Takes a mesh out of the list and lets go of its model.
void TUnk80195870::Unk7F059FB8(TUnk7F059C10 *a_pNode)
{
    T2GenericSList::Node *pNode = m_oList4.Begin();
    while (pNode != m_oList4.End()) {
        if (pNode == (T2GenericSList::Node *)a_pNode) {
            TUnk80195870Entry *pEntry = Unk7F05A2F0((TINT)a_pNode->m_pUnk2C);
            if (--pEntry->m_sUsers == 0) {
                TUnk801958A0::ms_pSingleton->Unk7F05F410((TUnk7F05F25C *)pEntry->m_iKey);
                pEntry->m_iKey = 0;
            }
            a_pNode->m_pUnk2C = TNULL;
            m_oList4.Erase(pNode, pNode->Next());
            return;
        }
        pNode = pNode->Next();
    }
}

// Updates the models of the listed meshes (and draws the loose ones).
void TUnk80195870::Unk7F05A07C()
{
    T2GenericSList::Node *pNode = m_oList4.Begin();
    while (pNode != m_oList4.End()) {
        TUnk7F059C10 *pMesh = (TUnk7F059C10 *)pNode;
        if (pMesh->m_iUnk20 != 0 && pMesh->m_iUnk24 != 0) {
            TMatrix44 mTransform;
            mTransform.SetFromQuaternion(*(TQuaternion *)pMesh->m_pUnk4);
            mTransform.GetTranslation() = pMesh->m_pUnk8->m_vUnk00;
            pMesh->m_pUnk2C->Unk7F05BBDC(mTransform);
            pMesh->m_pUnk2C->Unk7F05C010(1);
            pMesh->m_pUnk2C->m_vUnk20 = pMesh->m_vUnk10;
            pMesh->m_pUnk2C->Unk7F05C5A0(pMesh->m_fUnk28);
            pMesh->m_pUnk2C->Unk7F05D8B4();
            ((TUnk7F2A40E0 *)pMesh->m_pUnk2C->m_pUnk04)->RenderIfVisible();
            pMesh->m_pUnk2C->Unk7F05C010(0);
        }
        pNode = pNode->Next();
    }
    pNode = m_oList328.Begin();
    while (pNode != m_oList328.End()) {
        AModelInstance *pModel = (AModelInstance *)((TUnk80195870Item *)pNode)->m_iKey;
        pModel->Unk7F05BBDC(TMatrix44::ZERO);
        pModel->Unk7F05C010(1);
        pModel->Unk7F05C5A0(lbl_8004F1B0);
        pModel->Unk7F05D8B4();
        ((TUnk7F2A40E0 *)pModel->m_pUnk04)->RenderIfVisible();
        pModel->Unk7F05C010(0);
        pNode = pNode->Next();
    }
}

// A texture record of TUnk7F05A498's lists (0x20 bytes).
class TUnk7F05A510Node : public T2GenericDList::Node {
public:
    TUnk7F05A510Node() : m_pUnk08(TNULL), m_iUnk18(0), m_iUnk1C(0) {}

    // Sets the record up from a library entry (fn_7F05AB00).
    void Unk7F05AB00(const void *a_pEntry);
    // Lets the texture go and clears the name (fn_7F05AB6C).
    void Unk7F05AB6C();

    void *m_pUnk08;      // 0x8: the texture library's entry
    TString8 m_oName;    // 0xC
    TINT m_iUnk18;       // 0x18: the number of users
    TINT m_iUnk1C;       // 0x1C
};

TUnk7F05A498::TUnk7F05A498()
{
}

TUnk7F05A498::~TUnk7F05A498()
{
    Unk7F05A8E0();
}

// Deletes the unused records.
void TUnk7F05A498::Unk7F05A8E0()
{
    m_oFree.DeleteAll();
}

// Makes the 0x400 unused texture records.
void TUnk7F05A498::Init()
{
    for (TINT i = 0; i < 0x400; i++)
        m_oFree.PushBack(new TUnk7F05A510Node);
}

// Finds the record of the texture with a name (TNULL if there is none).
TUnk7F05A510 *TUnk7F05A498::Unk7F05A510(const TCHAR *a_szName)
{
    if (TStringManager::String8Length(a_szName) <= 0)
        return TNULL;
    T2DList<TUnk7F05A510Node>::Iterator it;
    T2DList<TUnk7F05A510Node>::Iterator itEnd;
    for (it = m_oActive.Begin(), itEnd = m_oActive.End(); it != itEnd; ++it) {
        if (TStringManager::String8CompareNoCase(it->m_oName.m_pBuffer, a_szName, -1) == 0)
            return (TUnk7F05A510 *)(TUnk7F05A510Node *)it;
    }
    return TNULL;
}

// Loads a texture library file and registers its textures.
TINT TUnk7F05A498::Unk7F05A5E4(const TCHAR *a_szName)
{
    TTRB *pTRB = new TTRB;
    pTRB->Load(a_szName, 0);
    return (TINT)Unk7F05A644(pTRB);
}

// The wrapper a texture record owns at 0x8 (8 bytes).
class TUnk7F060D94 {
public:
    TUnk7F060D94();
    ~TUnk7F060D94();
    void Init(const void *a_pEntry) __asm__("fn_7F060DD0");
    void Destroy() __asm__("Unk7F060F64__12TUnk7F060D94");

    TINT m_iUnk0;
    TINT m_iUnk4;
};

// A block stack of pointers (game/Unk7F299EC0.cpp's class, 0x24 bytes here
// with its vector); the texture library keeps its records in one.
class TUnk7F05A510Node;
class TTextureStack {
public:
    TTextureStack(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize) __asm__("__12TUnk7F299EC0P11T2Allocatorii");
    ~TTextureStack() { Clear(); }
    void Push() __asm__("Push__12TUnk7F299EC0");
    // Pops every item (AApplication.cpp's copy).
    void Clear() __asm__("fn_7F0062A4");

    void **Unk7F05A9BC();
    void Unk7F05A9F0(TUnk7F05A510Node *const *a_ppNode);
    TINT Unk7F05AA38();
    void **Unk7F05AA40(TINT a_iIndex);

    TINT m_iUnk00;
    TINT m_iItemSize;         // 0x4
    TINT m_iBlockItems;       // 0x8
    TINT m_iCount;            // 0xC
    TUnk7F1ACPtrVec m_vBlocks; // 0x10: the elements pointer is at 0x20

    void **Blocks() { return (void **)m_vBlocks.m_poElements; }
};

// The last item's address.
void **TTextureStack::Unk7F05A9BC()
{
    return (void **)((TUINT8 *)Blocks()[(m_iCount - 1) / m_iBlockItems] + ((m_iCount - 1) % m_iBlockItems) * m_iItemSize);
}

// Pushes an item.
void TTextureStack::Unk7F05A9F0(TUnk7F05A510Node *const *a_ppNode)
{
    Push();
    void **ppSlot = Unk7F05A9BC();
    if (ppSlot != TNULL)
        *ppSlot = *a_ppNode;
}

TINT TTextureStack::Unk7F05AA38() { return m_iCount; }

void **TTextureStack::Unk7F05AA40(TINT a_iIndex)
{
    return (void **)((TUINT8 *)Blocks()[a_iIndex / m_iBlockItems] + (a_iIndex % m_iBlockItems) * m_iItemSize);
}

// One entry of a texture library's "TTL" table (0x34 bytes).
class TTextureEntry {
public:
    TINT m_iUnk00;
    const TCHAR *m_szName; // 0x4
    TUINT8 m_aUnk08[0x2C];
};

class TTextureTable {
public:
    TINT m_iCount;          // 0x0
    TTextureEntry *m_pEntries; // 0x4
};

// A loaded texture library: a list node, the stack of its records and the
// file (0x30 bytes).
class TTextureLibrary : public T2GenericDList::Node {
public:
    TTextureLibrary(TTRB *a_pTRB) : m_oRecords(&lbl_80197624, 0x40, 4), m_pTRB(a_pTRB) {}

    TTextureStack m_oRecords; // 0x8
    TTRB *m_pTRB;             // 0x2C
};

// The entry's name (defined at the end of this part, so it is called).
const TCHAR *Unk7F05ABD4(const TTextureEntry *a_pEntry) __asm__("fn_7F05ABD4");

// Registers every texture of a loaded library as a record.
void *TUnk7F05A498::Unk7F05A644(TTRB *a_pTRB)
{
    TTextureTable *pTable = (TTextureTable *)a_pTRB->GetSymbolAddress("TTL");
    TTextureLibrary *pLibrary = new TTextureLibrary(a_pTRB);
    m_oLibraries.PushBack(pLibrary);
    for (TINT i = 0; i < pTable->m_iCount; i++) {
        TTextureEntry *pEntry = &pTable->m_pEntries[i];
        if (Unk7F05A510(Unk7F05ABD4(pEntry)) == TNULL) {
            if (m_oFree.IsEmpty())
                TDebug_FinalPrintf("out of ATextureLibraryManager::AT2TextureNodes\n");
            TUnk7F05A510Node *pNode = m_oFree.PopBack();
            pNode->Unk7F05AB00(pEntry);
            m_oActive.PushBack(pNode);
            pLibrary->m_oRecords.Unk7F05A9F0(&pNode);
            pNode->m_iUnk18++;
        }
    }
    return pLibrary;
}

// Unloads a library: its records go back to the free list.
void TUnk7F05A498::Unk7F05A778(TINT a_iLibrary)
{
    TTextureLibrary *pLibrary = (TTextureLibrary *)a_iLibrary;
    for (TINT i = 0; i < pLibrary->m_oRecords.Unk7F05AA38(); i++) {
        TUnk7F05A510Node *pNode = *(TUnk7F05A510Node **)pLibrary->m_oRecords.Unk7F05AA40(i);
        pNode->m_iUnk18--;
        pNode->Remove();
        pNode->Unk7F05AB6C();
        m_oFree.PushBack(pNode);
    }
    if (pLibrary->m_pTRB)
        delete pLibrary->m_pTRB;
    pLibrary->Remove();
    delete pLibrary;
}

void TUnk7F05A510Node::Unk7F05AB00(const void *a_pEntry)
{
    TUnk7F060D94 *pWrapper = new TUnk7F060D94;
    m_pUnk08 = pWrapper;
    pWrapper->Init(a_pEntry);
    m_oName = ((const TTextureEntry *)a_pEntry)->m_szName;
    m_iUnk1C = ((TUnk7F060D94 *)m_pUnk08)->m_iUnk4;
}

void TUnk7F05A510Node::Unk7F05AB6C()
{
    m_iUnk1C = 0;
    ((TUnk7F060D94 *)m_pUnk08)->Destroy();
    if (m_pUnk08)
        delete (TUnk7F060D94 *)m_pUnk08;
    m_pUnk08 = TNULL;
    m_oName.Remove(0, m_oName.Length());
}


const TCHAR *Unk7F05ABD4(const TTextureEntry *a_pEntry) { return a_pEntry->m_szName; }

// The game's running number for these models.
extern TINT lbl_80195878 __asm__("lbl_80195878");
void Unk7F2BA138(TRenderInterface *a_pRenderer) __asm__("Unk7F2BA138__18TRenderGCInterface");

// Makes the model's short name from a path: the part after the last slash,
// up to the first underscore, at most 8 characters.
void TUnk7F05ABDC::Unk7F05B3CC(const TString8 &a_rPath, TString8 &a_rOut)
{
    TINT iFound = 0;
    TString8 oPath(a_rPath, TNULL);
    if (oPath.Length() > 8) {
        TINT iSlash;
        do {
            iSlash = iFound;
            iFound = oPath.Find('\\', iSlash + 1);
        } while (iFound >= 0);
        iFound = iSlash;
        do {
            iSlash = iFound;
            iFound = oPath.Find('/', iSlash + 1);
        } while (iFound >= 0);
        if (iSlash < 0 || iSlash >= oPath.Length() - 1)
            iSlash = 0;
        TINT iFirst = iSlash + 1;
        TINT iEnd = oPath.Find('_', iFirst);
        if (iEnd < 0)
            iEnd = oPath.Length() - 1;
        TINT iCount = iEnd - iFirst;
        if (iCount <= 0) {
            iCount = 8;
            iFirst = 0;
        } else if (iCount > 8) {
            iCount = 8;
        }
        a_rOut.Copy(oPath.m_pBuffer + iFirst, iCount);
    } else {
        a_rOut = oPath;
    }
}

// Loads the model for a path (the one with a number).
TManagedModel *TUnk7F05ABDC::Unk7F05AFAC(TFile *a_pFile, const TString8 &a_rPath)
{
    TString8 oShort((T2Allocator *)TNULL);
    Unk7F05B3CC(a_rPath, oShort);
    TManagedModel *pModel = new TManagedModel;
    if (pModel != TNULL)
        pModel->Create2(a_pFile);
    return pModel;
}

// Loads the model for a path (a lower-case name ending in ".trb").
TManagedModel *TUnk7F05ABDC::Unk7F05B034(const TString8 &a_rPath)
{
    TString8 oShort((T2Allocator *)TNULL);
    Unk7F05B3CC(a_rPath, oShort);
    TManagedModel *pModel = new TManagedModel;
    if (pModel != TNULL) {
        TString8 oFile(a_rPath, TNULL);
        oFile.MakeLower();
        if (oFile.Find(".trb", 0) < 0)
            oFile.Concat(".trb", -1);
        pModel->Create(oFile.m_pBuffer);
    }
    return pModel;
}

// The vtable-less base of the reference vector (0x14 + 0x14 is its vptr).
TUnk7F05ABDC::TUnk7F05ABDC(TINT a_iFromFile, const TString8 &a_rPath, const TString8 &a_rName)
    : m_iUnk00(lbl_80195878), m_pModel(TNULL), m_oName(a_rName, TNULL), m_oRefs(&lbl_80197624, 0x20, 0x20)
{
    m_vUnk2C = TVector3::VEC_ZERO;
    m_vUnk38 = TVector3::VEC_ZERO;
    m_pCollision = TNULL;
    m_iUnk48 = 0;
    m_iUnk4C = a_iFromFile;
    m_iUnk50 = a_iFromFile;
    if (a_iFromFile == 0) {
        m_pModel = Unk7F05B034(a_rPath);
    } else {
        TString8 oShort((T2Allocator *)TNULL);
        Unk7F05B3CC(a_rPath, oShort);
        m_pModel = new TManagedModel;
    }
    lbl_80195878++;
    if (a_iFromFile == 0)
        Unk7F05AF44();
}

// Lets go of the collision entity (and makes it again if it was asked for).
void TUnk7F05ABDC::Unk7F05AF0C()
{
    if (m_iUnk4C != 0) {
        m_iUnk4C = 0;
        Unk7F05AF44();
    }
}

// Another constructor: the name is the path and the model comes from
// fn_7F05AFAC.
TUnk7F05ABDC::TUnk7F05ABDC(TFile *a_pFile, const TString8 &a_rPath)
    : m_iUnk00(lbl_80195878), m_pModel(TNULL), m_oName(a_rPath, TNULL), m_oRefs(&lbl_80197624, 0x20, 0x20)
{
    m_vUnk2C = TVector3::VEC_ZERO;
    m_vUnk38 = TVector3::VEC_ZERO;
    m_pCollision = TNULL;
    m_iUnk48 = 0;
    m_iUnk4C = 0;
    m_iUnk50 = 0;
    m_pModel = Unk7F05AFAC(a_pFile, a_rPath);
    lbl_80195878++;
    Unk7F05AF44();
}

// Makes the 0x94-byte collision set if the model has any collision data.
TBOOL TUnk7F05ABDC::Unk7F05AF44()
{
    if (*(TINT *)((TUINT8 *)*(TINT **)m_pModel + 0xD0) > 0) {
        m_pCollision = new TUnk7F067434;
        m_pCollision->Unk7F0674F8(*(void **)m_pModel);
    }
    return TFALSE;
}

// Updates and draws every instance of the model.
void TUnk7F05ABDC::Unk7F05B5C0(TFLOAT a_fDeltaTime)
{
    RefVector::Iterator itEnd = m_oRefs.End();
    for (RefVector::Iterator it = m_oRefs.Begin(); it != itEnd; ++it) {
        ((TUnk7F2A40E0 *)it.Value()->m_pUnk04)->Update(a_fDeltaTime);
        it.Value()->Unk7F05D900(a_fDeltaTime);
    }
}

void TUnk7F05ABDC::Unk7F05B68C()
{
    RefVector::Iterator itEnd = m_oRefs.End();
    for (RefVector::Iterator it = m_oRefs.Begin(); it != itEnd; ++it)
        ((TUnk7F2A40E0 *)it.Value()->m_pUnk04)->RenderIfVisible();
}

extern TINT lbl_8019587C __asm__("lbl_8019587C");

// A unique instance name: the short model name and a running number.
TString8 TUnk7F05ABDC::Unk7F05B4E8(const TString8 &a_rPath)
{
    TString8 oShort((T2Allocator *)TNULL);
    TString8 oName((T2Allocator *)TNULL);
    Unk7F05B3CC(a_rPath, oShort);
    TINT iNumber = lbl_8019587C;
    lbl_8019587C++;
    oName.Format("%s%i", oShort.m_pBuffer, iNumber % 1000);
    return oName;
}

extern const TFLOAT lbl_8004F358 __asm__("lbl_8004F358");
extern const TFLOAT lbl_8004F35C __asm__("lbl_8004F35C");
TUnk7F2A40E0 *Unk7F2A498C(TManagedModel *a_pModel, const TCHAR *a_szName) __asm__("CreateSceneObject__13TManagedModel");

// Makes a model instance of the model and keeps a reference to it.
TRef<AModelInstance> TUnk7F05ABDC::Unk7F05B10C()
{
    TManagedModel *pModel = m_pModel;
    TUnk7F2A40E0 *pScene = Unk7F2A498C(pModel, Unk7F05B4E8(m_oName).m_pBuffer);
    TRef<AModelInstance> oRef(new AModelInstance(this, (TUnk7F2A7624 *)pScene, 0));
    m_oRefs.PushBack(oRef);
    TFLOAT fFar = TUnk7F055728::ms_pSingleton->m_fUnk14;
    TFLOAT fNear = fFar * 0.7f;
    TFLOAT fEnd = fFar * 0.8f;
    TUINT8 *pScn = (TUINT8 *)pScene;
    *(TFLOAT *)(pScn + 0x7C) = fNear;
    *(TFLOAT *)(pScn + 0x80) = fEnd;
    *(TUINT32 *)(pScn + 0x70) |= 2;
    *(TFLOAT *)(pScn + 0x84) = 1.0f / (fEnd - fNear);
    return oRef;
}

// Takes one instance out of the list of references.
void TUnk7F05ABDC::Unk7F05B290(AModelInstance *a_pInstance)
{
    RefVector::Iterator itEnd = m_oRefs.End();
    for (RefVector::Iterator it = m_oRefs.Begin(); it != itEnd; ++it) {
        if (it.Value() == a_pInstance) {
            m_oRefs.At(it.Index()) = m_oRefs.Back();
            m_oRefs.PopBack();
            return;
        }
    }
}

// The destructor: deletes the collision entity, frees the instances and
// the model.
TUnk7F05ABDC::~TUnk7F05ABDC()
{
    if (m_pCollision != TNULL)
        delete m_pCollision;
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    Unk7F2BA138(TRenderInterface::ms_pSingleton);
    if (m_pModel)
        delete m_pModel;
}

void Unk7F05B9B0(TModelInstance *a_pInstance, TUnk7F054400 *a_pObject) __asm__("fn_7F05B9B0");

// The custom render callback the model instance sets on its TModelInstance:
// which of the two render functions takes it depends on a flag of the model.
void Unk7F05B9B0(TModelInstance *a_pInstance, TUnk7F054400 *a_pObject)
{
    TBOOL bFlag = TTRUE;
    if (!(a_pObject->m_pModel->m_uiUnk14 & 8))
        bFlag = TFALSE;
    if (bFlag)
        Unk7F054400(a_pInstance, a_pObject);
    else
        Unk7F054764(a_pInstance, a_pObject);
}

// The model instance's constructor: the defaults of its transform state and
// the hook it leaves in the transform object.
AModelInstance::AModelInstance(TUnk7F05ABDC *a_pModel, TUnk7F2A7624 *a_pTransform, TINT a_iUnk)
    : m_pUnk04(a_pTransform), m_oEmitter8(this), m_uiUnk14(0), m_pUnk18(a_pModel),
      m_vUnk20(1.0f, 1.0f, 1.0f, 1.0f), m_fUnk30(0.0f), m_vUnk40(0.0f, 0.0f, 0.0f, 0.0f),
      m_vUnk50(0.0f, 0.0f, 0.0f, 1.0f), m_vUnk60(0.0f, 0.0f, 0.0f, 1.0f),
      m_vUnk70(0.0f, 0.0f, 0.0f, 1.0f), m_vUnk80(0.0f, 0.0f, 0.0f, 1.0f)
{
    m_aiUnk98[0] = 0;
    m_aiUnk98[1] = 0;
    m_aiUnk98[2] = 0;
    m_aiUnk98[3] = 0;
    m_aiUnk98[4] = 0;
    m_aiUnk98[5] = 0;
    m_fUnkB0 = 1.0f;
    m_uiUnk14 |= 1;
    m_fUnkB4 = 0.0f;
    Unk7F05C010(a_iUnk);
    m_pUnk90 = &m_vUnk20;
    m_pUnk94 = this;
    TUINT8 *pHook = (TUINT8 *)m_pUnk04->m_pUnk04;
    *(void **)(pHook + 0xC) = (void *)Unk7F05B9B0;
    *(TVector4 ***)(pHook + 0x10) = (TVector4 **)&m_pUnk90;
}

// The destructor: deletes the transform object. TRefCounted's destructor
// then sets the count to -1, after the emitter's.
AModelInstance::~AModelInstance()
{
    ((TUnk7F2A40E0 *)m_pUnk04)->Delete();
    m_pUnk04 = TNULL;
}

// The transform object's skeleton data, two and three pointers deep.
TUnk7F05BBAC *AModelInstance::Unk7F05BBAC()
{
    return *(TUnk7F05BBAC **)(*(TINT *)(*(TINT *)((TUINT8 *)m_pUnk04 + 4) + 4) + 8);
}

TSkeletonInstance *AModelInstance::Unk7F05BBC0()
{
    return (TSkeletonInstance *)*(TINT *)(*(TINT *)((TUINT8 *)m_pUnk04 + 4) + 4);
}

TString8 *AModelInstance::Unk7F05BBD0()
{
    return &m_pUnk18->m_oName;
}

// Shows or hides the model and tells the listeners (events 2 and 3).
void AModelInstance::Unk7F05C010(TINT a_iUnk)
{
    if (a_iUnk == 1 && (m_uiUnk14 & 1) == 0) {
        TUnk7F2A40E0 *pObject = (TUnk7F2A40E0 *)m_pUnk04;
        pObject->m_eFlags |= 1;
        TINT iEvent = 2;
        m_oEmitter8.Throw(&iEvent);
    } else if (a_iUnk == 0 && (m_uiUnk14 & 1)) {
        TUnk7F2A40E0 *pObject = (TUnk7F2A40E0 *)m_pUnk04;
        pObject->m_eFlags &= ~1;
        TINT iEvent = 3;
        m_oEmitter8.Throw(&iEvent);
    }
    if (a_iUnk == 1)
        m_uiUnk14 |= 1;
    else
        m_uiUnk14 &= ~1U;
}

void AModelInstance::Unk7F05C5A0(TFLOAT a_fUnk)
{
    TUINT8 *pObject = (TUINT8 *)m_pUnk04;
    *(TFLOAT *)(pObject + 0x88) = a_fUnk;
    *(TUINT32 *)(pObject + 0x70) |= 4;
}

TFLOAT AModelInstance::Unk7F05C5B8()
{
    return *(TFLOAT *)((TUINT8 *)m_pUnk04 + 0x88);
}

// Registers a callback and its argument.
void AModelInstance::Unk7F05D948(void (*a_pCallback)(void *), void *a_pArg)
{
    if (a_pCallback != TNULL)
        Unk7F05DA1C();
    m_aiUnk98[2] = (TINT)a_pCallback;
    m_aiUnk98[3] = (TINT)a_pArg;
}

void AModelInstance::Unk7F05D988()
{
    void (*pCallback)(void *) = (void (*)(void *))m_aiUnk98[2];
    if (pCallback != TNULL)
        pCallback((void *)m_aiUnk98[3]);
}

// Starts a blend to a state over a time (m_aiUnk98[4] is the current state).
void AModelInstance::Unk7F05D9BC(TINT a_iState, TFLOAT a_fTime)
{
    if (!(a_fTime <= 0.0f) && a_iState != m_aiUnk98[4]) {
        m_fUnkB0 = 0.0f;
        m_aiUnk98[5] = a_iState;
        m_fUnkB4 = 1.0f / a_fTime;
        return;
    }
    m_aiUnk98[4] = a_iState;
    m_aiUnk98[5] = a_iState;
    m_fUnkB0 = 1.0f;
    m_fUnkB4 = 0.0f;
}

// Sets the model cache's 0x48 flag.
void AModelInstance::Unk7F05DA1C()
{
    m_pUnk18->m_iUnk48 = 1;
}

extern TINT lbl_80197338 __asm__("lbl_80197338");
extern TMatrix44 lbl_8010DA40 __asm__("lbl_8010DA40");
extern TMatrix44 lbl_8010DAF0 __asm__("lbl_8010DAF0");

// Sets the model's transform from a matrix: the matrix turned by a
// constant one, with the translation kept.
void AModelInstance::Unk7F05BBDC(const TMatrix44 &a_rcTransform)
{
    if (lbl_80197338 == 0)
        lbl_80197338 = 1;
    TMatrix44 mResult;
    mResult.Multiply(a_rcTransform, lbl_8010DAF0);
    TMatrix44 mTurned = mResult;
    lbl_8010DA40 = mTurned;
    lbl_8010DA40.GetTranslation() = a_rcTransform.GetTranslation();
    ((TTransformObject *)((TUINT8 *)m_pUnk04 + 0x10))->SetMatrix(lbl_8010DA40);
}

extern TMatrix44 lbl_8010DB30 __asm__("lbl_8010DB30");

// Writes the model's world matrix (the transform turned by a constant
// matrix, translation kept).
void AModelInstance::Unk7F05BDBC(TMatrix44 &a_rMatrix)
{
    ((TTransformObject *)((TUINT8 *)m_pUnk04 + 0x10))->GetLocalMatrixImp(a_rMatrix);
    TVector4 vTranslation = a_rMatrix.GetTranslation();
    TMatrix44 mCopy = a_rMatrix;
    a_rMatrix.Multiply(mCopy, lbl_8010DB30);
    a_rMatrix.GetTranslation() = vTranslation;
}

// Builds a matrix that looks along a direction (fn_7F05C334).
void Unk7F05C334(TMatrix44 *a_pOut, const TVector4 *a_pDir) __asm__("fn_7F05C334");

// Places the model at a position looking along a direction.
void AModelInstance::Unk7F05BD54(const TVector4 &a_rVec, const TVector4 &a_rDir)
{
    TMatrix44 mTransform;
    Unk7F05C334(&mTransform, &a_rDir);
    mTransform.GetTranslation() = a_rVec;
    Unk7F05BBDC(mTransform);
}

// Moves the model, keeping its direction.
void AModelInstance::Unk7F05BEC0(const TVector4 &a_rVec)
{
    TMatrix44 mTransform;
    Unk7F05BDBC(mTransform);
    mTransform.GetTranslation() = a_rVec;
    Unk7F05BBDC(mTransform);
}

// The model's translation (the member in the header has no argument: three
// callers leave r4 alone, so this is the same function with its argument).
void Unk7F05BF24(AModelInstance *a_pThis, TVector4 &a_rOut) __asm__("fn_7F05BF24");

void Unk7F05BF24(AModelInstance *a_pThis, TVector4 &a_rOut)
{
    TMatrix44 mTransform;
    a_pThis->Unk7F05BDBC(mTransform);
    a_rOut = mTransform.GetTranslation();
}

// The model's second matrix row (its direction).
void AModelInstance::Unk7F05BFBC(TVector4 &a_rOut)
{
    TMatrix44 mTransform;
    Unk7F05BDBC(mTransform);
    a_rOut = mTransform.AsBasisVector4(BASISVECTOR_UP);
}

// Looks the model along a direction from where it is.
void AModelInstance::Unk7F05BF78(const TVector4 &a_rVec)
{
    TVector4 vPosition;
    ::Unk7F05BF24(this, vPosition);
    Unk7F05BD54(vPosition, a_rVec);
}

// Sets bit 1 of the flags and tells the listeners (event 1 or 0).
void AModelInstance::Unk7F05C0D0(TINT a_iUnk)
{
    if (a_iUnk == 1 && ((m_uiUnk14 >> 1) & 1) == 0) {
        TINT iEvent = 0;
        m_oEmitter8.Throw(&iEvent);
    } else if (a_iUnk == 0 && ((m_uiUnk14 >> 1) & 1) == 1) {
        TINT iEvent = 1;
        m_oEmitter8.Throw(&iEvent);
    }
    if (a_iUnk == 1)
        m_uiUnk14 |= 2;
    else
        m_uiUnk14 &= 0xFD;
}

// The unit's static vectors and matrices: their constructors are the
// unit's static initialiser (fn_7F05DA2C, called by fn_7F05DB90).
TVector4 lbl_8010DA80(0.0f, -1.0f, 0.0f, 1.0f);
TVector4 lbl_8010DA90(0.0f, -1.0f, 0.0f, 1.0f);
TVector4 lbl_8010DAA0(0.0f, 0.0f, 1.0f, 1.0f);
TMatrix44 lbl_8010DAB0(0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_8010DAF0(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_8010DB30(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

// Looks a bone up by name in the skeleton.
TINT AModelInstance::Unk7F05C16C(const TString8 &a_rName)
{
    TUINT8 *pTransform = (TUINT8 *)m_pUnk04;
    TUINT8 *pSecond = *(TUINT8 **)(pTransform + 4);
    TSkeleton *pSkeleton = *(TSkeleton **)(*(TUINT8 **)(pSecond + 4) + 8);
    return pSkeleton->GetBoneID(a_rName, a_rName.Length());
}

TINT AModelInstance::Unk7F05C1C0(const TString8 &a_rName)
{
    TINT iBone = Unk7F05C16C(a_rName);
    if (iBone == -1)
        (*(TSkeleton **)(*(TUINT8 **)(*(TUINT8 **)((TUINT8 *)m_pUnk04 + 4) + 4) + 8))->Unk7F2A247C(0);
    return iBone;
}

// A bone's transform with the model's scale applied to its translation.
void AModelInstance::Unk7F05C214(TINT a_iBone, TMatrix44 &a_rMatrix)
{
    ((TUnk7F2A40E0 *)m_pUnk04)->m_pModelInstance->m_pSkeletonInstance->GetBoneTransformCurrent(a_iBone, a_rMatrix);
    a_rMatrix.GetTranslation().Multiply(m_vUnk20);
}

// The bone's transform in the world: the model's own matrix times the
// bone's.
void AModelInstance::Unk7F05C25C(TINT a_iBone, TMatrix44 &a_rMatrix)
{
    TMatrix44 mBone;
    ((TUnk7F2A40E0 *)m_pUnk04)->m_pModelInstance->m_pSkeletonInstance->GetBoneTransformCurrent(a_iBone, mBone);
    mBone.GetTranslation().Multiply(m_vUnk20);
    ((TTransformObject *)((TUINT8 *)m_pUnk04 + 0x10))->GetLocalMatrixImp(a_rMatrix);
    TMatrix44 mModel = a_rMatrix;
    a_rMatrix.Multiply(mModel, mBone);
}

// Keeps the angle at 0x30 in [0, 2 pi] after adding a turn.
void AModelInstance::Unk7F05D520(TFLOAT a_fUnk)
{
    m_fUnk30 += a_fUnk;
    if (!(lbl_801984D0 >= m_fUnk30)) {
        do {
            m_fUnk30 -= lbl_801984D0;
        } while (lbl_801984D0 < m_fUnk30);
    }
    if (!(m_fUnk30 >= 0.0f)) {
        do {
            m_fUnk30 += lbl_801984D0;
        } while (m_fUnk30 < 0.0f);
    }
}

void AModelInstance::Unk7F05D584(const TVector4 &a_rVec)
{
    m_vUnk40 = a_rVec;
}

// Sets the two words at 0x98 from the entry the manager at lbl_80195918 gives.
class TUnk80195918 {
public:
    TINT *Unk7F06CDA0(TINT a_iIndex) __asm__("Unk7F06CDA0__12TUnk7F06A114i");
    static TUnk80195918 *ms_pSingleton __asm__("lbl_80195918");
};

void AModelInstance::Unk7F05D82C()
{
    TINT *pEntry = TUnk80195918::ms_pSingleton->Unk7F06CDA0(0);
    m_aiUnk98[0] = pEntry[0];
    m_aiUnk98[1] = pEntry[1];
}

void AModelInstance::Unk7F05D870()
{
    TINT *pEntry = TUnk80195918::ms_pSingleton->Unk7F06CDA0(1);
    m_aiUnk98[0] = pEntry[0];
    m_aiUnk98[1] = pEntry[1];
}

// Moves the blend of the state at 0xA8 towards the one at 0xAC.
void AModelInstance::Unk7F05D900(TFLOAT a_fDeltaTime)
{
    TINT iTarget = m_aiUnk98[5];
    if (m_aiUnk98[4] != iTarget) {
        TFLOAT fBlend = m_fUnkB4 * a_fDeltaTime + m_fUnkB0;
        m_fUnkB0 = fBlend;
        if (!(fBlend < 1.0f)) {
            m_fUnkB0 = 1.0f;
            m_aiUnk98[4] = iTarget;
            m_fUnkB4 = 0.0f;
        }
    }
}

// The model behind an instance (instance -> scene object -> model instance
// -> model).
TBOOL AModelInstance::Unk7F05C628()
{
    TMaterial *pMaterial = ModelOf(this)->m_LODs[0].ppMeshes[0]->m_pMaterial;
    return pMaterial->IsA(&ASkinMaterial::ms_oClass);
}

TINT AModelInstance::Unk7F05C5C4()
{
    TMaterial *pMaterial = ModelOf(this)->m_LODs[0].ppMeshes[0]->m_pMaterial;
    return pMaterial->IsA(&AFXMaterial::ms_oClass);
}

// Sets the blend mode of every material of the model (0 for the lit ones
// and the FX ones).
void AModelInstance::Unk7F05C68C()
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&ASkinMaterial::ms_oClass) ||
                pMaterial->IsA(&AWorldMaterial::ms_oClass) ||
                pMaterial->IsA(&ANTWorldMaterial::ms_oClass)) {
                ((AWorldMaterial *)pMaterial)->SetBlendMode(0);
            } else if (pMaterial->IsA(&AFXMaterial::ms_oClass)) {
                ((AFXMaterial *)pMaterial)->SetBlendMode(0);
            }
        }
    }
}

void AModelInstance::Unk7F05C808()
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&ASkinMaterial::ms_oClass))
                ((ASkinMaterial *)pMaterial)->SetBlendMode(1);
            else if (pMaterial->IsA(&AWorldMaterial::ms_oClass))
                ((AWorldMaterial *)pMaterial)->SetBlendMode(2);
            else if (pMaterial->IsA(&ANTWorldMaterial::ms_oClass))
                ((ANTWorldMaterial *)pMaterial)->SetBlendMode(1);
            else if (pMaterial->IsA(&AFXMaterial::ms_oClass))
                ((AFXMaterial *)pMaterial)->SetBlendMode(1);
        }
    }
}

// Sets every material to blend mode 2 if the model's are FX ones.
void AModelInstance::Unk7F05C990()
{
    if (Unk7F05C5C4() == 1) {
        TModel *pModel = ModelOf(this);
        for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
            TModelLOD *pLOD = &pModel->m_LODs[iLOD];
            for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++)
                ((AFXMaterial *)pLOD->ppMeshes[iMesh]->m_pMaterial)->SetBlendMode(2);
        }
    } else {
        Unk7F05C808();
    }
}

// Calls Unk7F050240(1) on every FX mesh's materials (CA5C) or (0) (CB24).
void AModelInstance::Unk7F05CA5C()
{
    if (Unk7F05C5C4() == 1) {
        TModel *pModel = ModelOf(this);
        for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
            TModelLOD *pLOD = &pModel->m_LODs[iLOD];
            for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
                AFXMesh *pMesh = (AFXMesh *)pLOD->ppMeshes[iMesh];
                for (TINT i = 0; i < 3; i++) {
                    AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)pMesh->m_apMaterials[i];
                    if (pMaterial)
                        pMaterial->Unk7F050240(1);
                }
            }
        }
    }
}

void AModelInstance::Unk7F05CB24()
{
    if (Unk7F05C5C4() == 1) {
        TModel *pModel = ModelOf(this);
        for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
            TModelLOD *pLOD = &pModel->m_LODs[iLOD];
            for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
                AFXMesh *pMesh = (AFXMesh *)pLOD->ppMeshes[iMesh];
                for (TINT i = 0; i < 3; i++) {
                    AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)pMesh->m_apMaterials[i];
                    if (pMaterial)
                        pMaterial->Unk7F050240(0);
                }
            }
        }
    }
}

// Blend modes by class: skin 5, world 4, NT world 3, FX 4.
void AModelInstance::Unk7F05CBEC()
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&ASkinMaterial::ms_oClass))
                ((ASkinMaterial *)pMaterial)->SetBlendMode(5);
            else if (pMaterial->IsA(&AWorldMaterial::ms_oClass))
                ((AWorldMaterial *)pMaterial)->SetBlendMode(4);
            else if (pMaterial->IsA(&ANTWorldMaterial::ms_oClass))
                ((ANTWorldMaterial *)pMaterial)->SetBlendMode(3);
            else if (pMaterial->IsA(&AFXMaterial::ms_oClass))
                ((AFXMaterial *)pMaterial)->SetBlendMode(4);
        }
    }
}

// Stores a value in every FX material (the other classes' checks do nothing).
void AModelInstance::Unk7F05CD80(TINT a_iUnk)
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&AFXMaterial::ms_oClass)) {
                ((AFXMaterial *)pMaterial)->m_iUnk4C = a_iUnk;
            } else if (!pMaterial->IsA(&ASkinMaterial::ms_oClass)) {
                if (!pMaterial->IsA(&AWorldMaterial::ms_oClass))
                    pMaterial->IsA(&ANTWorldMaterial::ms_oClass);
            }
        }
    }
}

// Calls Unk7F050260 / Unk7F050248 on the FX materials of the meshes.
void AModelInstance::Unk7F05CEC8(TINT a_iUnk1, TINT a_iUnk2)
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMesh *pMesh = pLOD->ppMeshes[iMesh];
            if (pMesh->IsA(&AFXMesh::ms_oClass)) {
                AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)((AFXMesh *)pMesh)->m_apMaterials[a_iUnk2];
                if (pMaterial)
                    pMaterial->Unk7F050260(a_iUnk1, 1);
            }
        }
    }
}

void AModelInstance::Unk7F05CFAC(TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMesh *pMesh = pLOD->ppMeshes[iMesh];
            if (pMesh->IsA(&AFXMesh::ms_oClass)) {
                AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)((AFXMesh *)pMesh)->m_apMaterials[a_iUnk2];
                if (pMaterial)
                    pMaterial->Unk7F050248(a_iUnk1, a_fUnk1, a_fUnk2);
            }
        }
    }
}

// Sets (D0AC) or clears (D180) the flag at 0x60 of every skin material's
// HAL copy, and bit 6 of the model's flags.
void AModelInstance::Unk7F05D0AC()
{
    m_uiUnk14 |= 0x40;
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&ASkinMaterialHAL::ms_oClass))
                ((ASkinMaterialHAL *)pMaterial)->m_iUnk60 = 0;
        }
    }
}

void AModelInstance::Unk7F05D180()
{
    m_uiUnk14 &= 0xBF;
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            TMaterial *pMaterial = pLOD->ppMeshes[iMesh]->m_pMaterial;
            if (pMaterial->IsA(&ASkinMaterialHAL::ms_oClass))
                ((ASkinMaterialHAL *)pMaterial)->m_iUnk60 = 1;
        }
    }
}

// Scales every LOD's bounding radius (once per mesh, as the original does).
void AModelInstance::Unk7F05D294(TFLOAT a_fScale)
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++)
            pLOD->m_aBoundingSphere[3] *= a_fScale;
    }
}

// Sets every LOD's bounding sphere centre and, if it is larger, its radius.
void AModelInstance::Unk7F05D2F0(const TVector4 &a_rVec)
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++) {
            *(TVector3 *)pLOD->m_aBoundingSphere = a_rVec.AsVector3();
            if (!(pLOD->m_aBoundingSphere[3] >= a_rVec.w))
                pLOD->m_aBoundingSphere[3] = a_rVec.w;
        }
    }
}

// Sets flag 8 on every material.
void AModelInstance::Unk7F05D374()
{
    TModel *pModel = ModelOf(this);
    for (TINT iLOD = 0; iLOD < pModel->m_iNumLODs; iLOD++) {
        TModelLOD *pLOD = &pModel->m_LODs[iLOD];
        for (TINT iMesh = 0; iMesh < pLOD->iNumMeshes; iMesh++)
            pLOD->ppMeshes[iMesh]->m_pMaterial->SetFlags(8, 1);
    }
}

// The same plus the texture stages and alphas, and an opacity (the header's
// member has no argument: its callers leave f1 alone).
void Unk7F05D414(AModelInstance *a_pThis, TFLOAT a_fOpacity) __asm__("fn_7F05D414");

void Unk7F05D414(AModelInstance *a_pThis, TFLOAT a_fOpacity)
{
    a_pThis->Unk7F05D374();
    TUnk7F2A40E0 *pObject = (TUnk7F2A40E0 *)a_pThis->m_pUnk04;
    pObject->SetTextureStages(0, -1, -1, -1);
    pObject->SetTextureAlphas(0x80, 0, 0, 0);
    TUINT8 *pBytes = (TUINT8 *)a_pThis->m_pUnk04;
    *(TFLOAT *)(pBytes + 0x88) = a_fOpacity;
    *(TUINT32 *)(pBytes + 0x70) |= 4;
}

// Hands the model's transform to the next function (fn_7F05D254 is empty).
void Unk7F05D254(AModelInstance *a_pThis, TMatrix44 &a_rMatrix) __asm__("fn_7F05D254");
void Unk7F05D254(AModelInstance *, TMatrix44 &) {}
void Unk7F05D258(AModelInstance *a_pThis) __asm__("fn_7F05D258");
void Unk7F05D258(AModelInstance *a_pThis)
{
    TMatrix44 mTransform;
    a_pThis->Unk7F05BDBC(mTransform);
    Unk7F05D254(a_pThis, mTransform);
}

// Turns the model to face the camera.
void AModelInstance::Unk7F05D8B4()
{
    if (m_uiUnk14 & 0x10)
        Unk7F05D5AC();
    if (m_uiUnk14 & 0x20)
        ::Unk7F05D258(this);
}

// Builds a matrix that looks along a direction, with the up axis +Y (the
// first row is up x direction).
void Unk7F05C334(TMatrix44 *a_pOut, const TVector4 *a_pDir)
{
    TVector3 vDir(a_pDir->x, a_pDir->y, a_pDir->z);
    TVector4 &rRight = a_pOut->AsBasisVector4(BASISVECTOR_RIGHT);
    TVector4 &rUp = a_pOut->AsBasisVector4(BASISVECTOR_UP);
    TVector4 &rForward = a_pOut->AsBasisVector4(BASISVECTOR_FORWARD);
    rUp.x = TVector3::VEC_POSY.x;
    rUp.y = TVector3::VEC_POSY.y;
    rUp.z = TVector3::VEC_POSY.z;
    rForward.x = a_pDir->x;
    rForward.y = a_pDir->y;
    rForward.z = a_pDir->z;
    a_pOut->GetTranslation() = TVector4::VEC_ZERO;
    rRight.x = TVector3::VEC_POSY.y * vDir.z - TVector3::VEC_POSY.z * vDir.y;
    rRight.z = TVector3::VEC_POSY.x * vDir.y - TVector3::VEC_POSY.y * vDir.x;
    rRight.y = TVector3::VEC_POSY.z * vDir.x - TVector3::VEC_POSY.x * vDir.z;
    rRight.w = 0.0f;
    rUp.w = 0.0f;
    rForward.w = 0.0f;
}

// Turns the model to face the camera: its up vector at 0x40 is kept unless
// it is (nearly) along the view direction.
void AModelInstance::Unk7F05D5AC()
{
    ACamera *pCamera = (ACamera *)TUnk7F01FCE8::ms_pSingleton->GetUnk4();
    TVector4 vCamera = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    TVector4 vDirection(vCamera.x, vCamera.y, vCamera.z, vCamera.w);
    TVector4 vPosition;
    ::Unk7F05BF24(this, vPosition);
    vDirection.x -= vPosition.x;
    vDirection.y -= vPosition.y;
    vDirection.z -= vPosition.z;
    vDirection.Normalise();
    TMatrix44 mTurn = TMatrix44::IDENTITY;
    if (m_vUnk40.MagnitudeSq() < 0.01f || !(vDirection.Unk7F299154(m_vUnk40) > 0.99f)) {
        TVector4 vForward(-pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_UP).x, -pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_UP).y, -pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_UP).z, 1.0f);
        mTurn.Unk7F2933F8(vDirection, vForward);
    } else {
        mTurn.Unk7F2933F8(m_vUnk40, vDirection);
        TVector4 &rRight = mTurn.AsBasisVector4(BASISVECTOR_RIGHT);
        rRight.x = -rRight.x;
        rRight.y = -rRight.y;
        rRight.z = -rRight.z;
        TVector4 &rForward = mTurn.AsBasisVector4(BASISVECTOR_FORWARD);
        rForward.x = -rForward.x;
        rForward.y = -rForward.y;
        rForward.z = -rForward.z;
    }
    if (m_fUnk30 != 0.0f)
        mTurn.Unk7F293358(m_fUnk30);
    ::Unk7F05BF24(this, mTurn.GetTranslation());
    Unk7F05BBDC(mTurn);
}

// Builds the matrix with the given up vector that looks along a direction
// (the direction is made square to the up vector first). OpenToshi's
// LookAtDirection does the same (TMatrix44::Unk7F2933F8).
void Unk7F05C418(TMatrix44 *a_pOut, const TVector4 *a_pUp, const TVector4 *a_pDir) __asm__("fn_7F05C418");

void Unk7F05C418(TMatrix44 *a_pOut, const TVector4 *a_pUp, const TVector4 *a_pDir)
{
    TFLOAT fDot = a_pUp->Unk7F299154(*a_pDir);
    TVector4 vAlong;
    vAlong.Multiply(*a_pUp, fDot);
    TVector4 vForward(a_pDir->x - vAlong.x, a_pDir->y - vAlong.y, a_pDir->z - vAlong.z, a_pDir->w);
    vForward.Normalise();
    TVector4 vRight;
    vRight.CrossProduct(vForward, *a_pUp);
    vRight.Normalise();
    TVector4 vDown(-a_pUp->x, -a_pUp->y, -a_pUp->z, a_pUp->w);
    a_pOut->Identity();
    a_pOut->AsBasisVector4(BASISVECTOR_RIGHT) = vRight;
    a_pOut->AsBasisVector4(BASISVECTOR_UP) = vDown;
    a_pOut->AsBasisVector4(BASISVECTOR_FORWARD) = vForward;
}

// Stores an opacity on the scene object and flags it (the same as
// fn_7F05C5A0, a second copy).
void AModelInstance::Unk7F05D508(TFLOAT a_fUnk)
{
    TUINT8 *pObject = (TUINT8 *)m_pUnk04;
    *(TFLOAT *)(pObject + 0x88) = a_fUnk;
    *(TUINT32 *)(pObject + 0x70) |= 4;
}

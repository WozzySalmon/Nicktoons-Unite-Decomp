// Unit 0x7F053798-0x7F055728: the split-screen viewfinder and
// AMultiViewportManager.
#include <new>
#include "game/AMultiViewportManager.h"
#include "game/ATerrainInterface.h"
#include "game/TUnk7F053798.h"
#include "game/TUnk7F054400.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F05ABDC.h"
#include "game/TUnk7F2A7624.h"
#include "game/AFXShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/ASkinMeshHAL.h"
#include "game/TUnk80195864.h"
#include "game/TUnk7F055258.h"
#include "game/AApplication.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk80195670.h"
#include "toshi/TMath.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TTransformObject.h"
#include "toshi/TSkeleton.h"
#include "toshi/TVector4.h"
#include "toshi/TRenderContext.h"
#include "toshi/TMesh.h"
#include "toshi/TModel.h"

TDEFINE_CLASS(AMultiViewportManager, TObject, 0x10000, 4);

inline const TCHAR *AMultiViewportManager::UnkStripped() { return ""; }

// Other units' functions and data, kept under the original's names.
extern const TFLOAT lbl_801984EC __asm__("lbl_801984EC");
extern const TFLOAT lbl_801984F0 __asm__("lbl_801984F0");
extern TINT lbl_80197304 __asm__("lbl_80197304");
extern TINT lbl_80197308 __asm__("lbl_80197308");
extern TUnk80195864 *lbl_80195864 __asm__("lbl_80195864");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern TUnk7F21D4E8 *lbl_80195DF0 __asm__("lbl_80195DF0");
extern TMatrix44 lbl_8010D990 __asm__("lbl_8010D990");
extern TMatrix44 lbl_8010D9D0 __asm__("lbl_8010D9D0");
extern TMatrix44 lbl_8012EE50 __asm__("lbl_8012EE50");
extern TMaterial *lbl_801958B4 __asm__("lbl_801958B4");
static const TUnk7F055258Colour s_oAMultiViewportManagerColour = { 0.4f, 0.4f, 0.4f, 0.0f };

TFLOAT Unk7F312088(TFLOAT a_fValue) __asm__("fn_7F312088");
void Unk7F05FF4C(void *, void (*)(TUnk7F05ABDC *)) __asm__("Unk7F05FF4C__12TUnk7F05EF50PFP12TUnk7F05ABDC_v");

// The 0x20-byte camera descriptions.
void TUnk7F053E80::Unk7F053E48(TINT a_iUnk18, TFLOAT a_fUnk10, const TVector4 &a_rVec,
                                TUINT8 a_ucUnk14, TUINT8 a_ucUnk15, TUINT8 a_ucUnk16)
{
    m_vec00 = a_rVec;
    m_fUnk10 = a_fUnk10;
    m_aUnk14[0] = a_ucUnk14;
    m_aUnk14[1] = a_ucUnk15;
    m_aUnk14[2] = a_ucUnk16;
    m_iUnk18 = a_iUnk18;
}

void TUnk7F053E80::Unk7F053E80(const TVector4 &a_rPos, TFLOAT a_fDistance, TUINT8 &a_ruRed, TUINT8 &a_ruGreen,
                               TUINT8 &a_ruBlue)
{
    TFLOAT fNear = m_fUnk10 * 0.5f;
    TFLOAT fBlend = 1.0f;
    if (!(a_fDistance <= fNear)) {
        TFLOAT fRange = m_fUnk10 - fNear;
        fBlend = (m_fUnk10 - a_fDistance) / fRange;
    }
    TFLOAT fInvBlend = 1.0f - fBlend;
    a_ruRed = (TINT)(m_aUnk14[0] * fBlend) + (TINT)(fInvBlend * lbl_80195864->m_aucSource0[0]);
    a_ruGreen = (TINT)(m_aUnk14[1] * fBlend) + (TINT)(fInvBlend * lbl_80195864->m_aucSource0[1]);
    a_ruBlue = (TINT)(m_aUnk14[2] * fBlend) + (TINT)(fInvBlend * lbl_80195864->m_aucSource0[2]);
}

void TUnk7F053E80::Unk7F054054(const TVector4 &a_rVec, TFLOAT a_fUnk, TUINT8 &a_ruc0,
                                TUINT8 &a_ruc1, TUINT8 &a_ruc2, TVector4 &a_rOut)
{
    TFLOAT fBlend = 1.0f - (a_fUnk / m_fUnk10 - 0.5f) * 2.0f;
    TMath::Clip(fBlend, 0.0f, 1.0f);
    TFLOAT fInvBlend = 1.0f - fBlend;
    a_ruc0 = (TINT)(m_aUnk14[0] * fBlend) + (TINT)(fInvBlend * lbl_80195864->m_aucDest0[0]);
    a_ruc1 = (TINT)(m_aUnk14[1] * fBlend) + (TINT)(fInvBlend * lbl_80195864->m_aucDest0[1]);
    a_ruc2 = (TINT)(m_aUnk14[2] * fBlend) + (TINT)(fInvBlend * lbl_80195864->m_aucDest0[2]);

    TVector4 vDir = m_vec00 - a_rVec;
    vDir.Divide(a_fUnk);
    TVector4 vSun = lbl_80195864->m_vNormal;
    vSun.Normalise();
    a_rOut = vDir * fBlend + vSun * (1.0f - fBlend);
    a_rOut.Normalise();
}

// The viewfinder.
TUnk7F053798::TUnk7F053798(TINT a_iUnk04, TINT a_iUnk08)
{
    m_iUnk08 = a_iUnk08;
    m_iUnk04 = a_iUnk04;
    m_iUnk0C = 0;
    m_iUnk20 = 0;
    m_fUnk18 = 1.0f;
    m_pUnk10 = new TVector4[m_iUnk04];
    m_pUnk14 = (TUnk7F054460 *)TMalloc(m_iUnk04 * 4);
    m_pUnk1C = new TUnk7F053E80[m_iUnk08];
}

void TUnk7F053798::Unk7F053870(TINT a_iUnk)
{
    if (m_pUnk10)
        TFree(m_pUnk10);
    if (m_pUnk14)
        TFree(m_pUnk14);
    if (m_pUnk1C)
        TFree(m_pUnk1C);
    ms_pSingleton = TNULL;
    if (a_iUnk & 1)
        TFree(this);
}

void TUnk7F053798::Unk7F0538E4(TINT a_iUnk, TFLOAT a_fUnk, const TVector4 &a_rVec,
                               TUINT8 a_ucUnk1, TUINT8 a_ucUnk2, TUINT8 a_ucUnk3)
{
    if (m_iUnk20 < m_iUnk08) {
        TUnk7F053E80 *p = &m_pUnk1C[m_iUnk20];
        m_iUnk20++;
        p->Unk7F053E48(a_iUnk, a_fUnk, a_rVec, a_ucUnk1, a_ucUnk2, a_ucUnk3);
    }
}

void TUnk7F053798::Unk7F05392C()
{
    m_iUnk0C = 0;
    m_iUnk20 = 0;
}

void TUnk7F053798::Unk7F05393C()
{
    Unk7F05FF4C(lbl_801958A0, Unk7F053CF8);
}

void TUnk7F053798::Unk7F053968(AModelInstance *a_pObject)
{
    TFLOAT fBestSun = lbl_801984EC;
    TVector4 vPos;
    TINT i = 0;
    a_pObject->Unk7F05BF24Out(vPos);
    TINT iAmbient = -1;
    TINT iSun = -1;
    TFLOAT fBestAmbient = fBestSun;

    for (; i < m_iUnk20; i++) {
        switch (m_pUnk1C[i].m_iUnk18) {
        case 0: {
            TFLOAT fDistSq = TVector4::DistanceSq(m_pUnk1C[i].m_vec00, vPos);
            TFLOAT fRange = m_pUnk1C[i].m_fUnk10;
            if (!(fDistSq > fRange * fRange) && !(fDistSq >= fBestAmbient)) {
                fBestAmbient = fDistSq;
                iAmbient = i;
            }
            break;
        }
        case 1: {
            TFLOAT fDistSq = TVector4::DistanceSq(m_pUnk1C[i].m_vec00, vPos);
            TFLOAT fRange = m_pUnk1C[i].m_fUnk10;
            if (!(fDistSq > fRange * fRange) && !(fDistSq >= fBestSun)) {
                fBestSun = fDistSq;
                iSun = i;
            }
            break;
        }
        }
    }

    if (iAmbient >= 0) {
        TUINT8 uiRed, uiGreen, uiBlue;
        m_pUnk1C[iAmbient].Unk7F053E80(vPos, Unk7F312088(fBestAmbient), uiRed, uiGreen, uiBlue);
        a_pObject->m_vUnk60 = TVector4(uiRed * (1.0f / 255.0f), uiGreen * (1.0f / 255.0f), uiBlue * (1.0f / 255.0f), 1.0f);
    } else {
        a_pObject->m_vUnk60 = TVector4::VEC_ZERO;
    }
    if (iSun >= 0) {
        TVector4 vDir;
        TUINT8 uiRed, uiGreen, uiBlue;
        m_pUnk1C[iSun].Unk7F054054(vPos, Unk7F312088(fBestSun), uiRed, uiGreen, uiBlue, vDir);
        a_pObject->m_vUnk70 = vDir;
        a_pObject->m_vUnk80 = TVector4(uiRed * (1.0f / 255.0f), uiGreen * (1.0f / 255.0f), uiBlue * (1.0f / 255.0f), 1.0f);
    } else {
        a_pObject->m_vUnk70 = TVector4::VEC_ZERO;
        a_pObject->m_vUnk80 = TVector4::VEC_ZERO;
    }
}

extern TFLOAT lbl_80195848 __asm__("lbl_80195848");

// The model manager calls this for every model: each shown instance gets
// the float at 0x8C of its transform object, then goes to the viewfinder
// (flag 0x40) or has its three vectors cleared.
void TUnk7F053798::Unk7F053CF8(TUnk7F05ABDC *a_pModel)
{
    TUnk7F05ABDC::RefVector::Iterator itEnd = a_pModel->m_oRefs.End();
    for (TUnk7F05ABDC::RefVector::Iterator it = a_pModel->m_oRefs.Begin(); it != itEnd; ++it) {
        AModelInstance *pInstance = it.Value();
        if (pInstance->m_uiUnk14 & 1) {
            pInstance->m_pUnk04->m_fUnk8C = lbl_80195848;
            TBOOL bFlag = TTRUE;
            if (!(pInstance->m_uiUnk14 & 0x40))
                bFlag = TFALSE;
            if (bFlag) {
                ms_pSingleton->Unk7F053968(pInstance);
            } else {
                pInstance->m_vUnk70 = TVector4::VEC_ZERO;
                pInstance->m_vUnk80 = TVector4::VEC_ZERO;
                pInstance->m_vUnk60 = TVector4::VEC_ZERO;
            }
        }
    }
}

// Renders the instance's current LOD in two passes: first with every mesh's
// material set to lbl_801958B4, then with the model's (AModelInstance 0x98),
// each under the model-view matrix scaled by the instance's scale; then
// gives the meshes their materials back.
void Unk7F054400(TModelInstance *a_pInstance, TUnk7F054400 *a_pData)
{
    TModel *pModel = a_pInstance->m_pModel;
    TSkeletonInstance *pSkeleton = a_pInstance->m_pSkeletonInstance;
    if (g_oTheApp.m_unk78 == 0)
        pSkeleton->UpdateState();
    a_pData->m_pModel->Unk7F05D988();
    TRenderInterface::GetSingleton()->GetCurrentContext()->m_pCurrentSkeletonInstance = pSkeleton;

    TModelLOD &rLOD = pModel->m_LODs[a_pInstance->m_iCurrentLOD];
    if (rLOD.iNumMeshes <= 0)
        return;

    TMaterial *apMaterials[8];
    TMaterial *pFirstMaterial = lbl_801958B4;
    TMaterial *pSecondMaterial = (TMaterial *)a_pData->m_pModel->m_aiUnk98[0];
    for (TINT i = 0; i < rLOD.iNumMeshes; i++)
        apMaterials[i] = rLOD.ppMeshes[i]->m_pMaterial;

    for (TINT iPass = 0; iPass < 2; iPass++) {
        switch (iPass) {
        case 0:
            for (TINT i = 0; i < rLOD.iNumMeshes; i++)
                rLOD.ppMeshes[i]->m_pMaterial = pFirstMaterial;
            break;
        case 1:
            for (TINT i = 0; i < rLOD.iNumMeshes; i++)
                rLOD.ppMeshes[i]->m_pMaterial = pSecondMaterial;
            break;
        }

        if (lbl_80197304 == 0)
            lbl_80197304 = 1;

        TBOOL bScale = a_pData != TNULL;
        if (bScale) {
            TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
            lbl_8010D990 = pContext->m_oModelViewMatrix;
            TMatrix44 mScaled = lbl_8010D990;
            mScaled.Scale(*a_pData->m_pScale);
            pContext->SetModelViewMatrix(mScaled);
        }
        for (TINT i = 0; i < rLOD.iNumMeshes; i++)
            rLOD.ppMeshes[i]->Render();
        if (bScale)
            TRenderInterface::GetSingleton()->GetCurrentContext()->SetModelViewMatrix(lbl_8010D990);
    }

    for (TINT i = 0; i < rLOD.iNumMeshes; i++)
        rLOD.ppMeshes[i]->m_pMaterial = apMaterials[i];
}

// Mixes two packed colours' channel (shifted right by a_iShift) 255/256 of
// the way from a_uiFrom to a_uiTo.
static inline TINT BlendChannel(TUINT32 a_uiFrom, TUINT32 a_uiTo, TINT a_iShift, TFLOAT a_fT)
{
    TINT iFrom = (a_uiFrom >> a_iShift) & 0xFF;
    TINT iTo = (a_uiTo >> a_iShift) & 0xFF;
    return iFrom + (((iTo - iFrom) * (TINT)(a_fT * 255.0f)) >> 8);
}

// The normal render callback: sets the lights from the instance's ambient
// (m_vUnk60), sun (m_vUnk70 direction, m_vUnk80 colour) and extra (m_vUnk50)
// colours, over the defaults in lbl_80195864, then renders the LOD under the
// model-view matrix scaled by the instance's scale. Skin meshes take the
// material the instance picks (0xA8); effects meshes too, blending into a
// second one's texture (0xAC) by m_fUnkB0.


void Unk7F054764(TModelInstance *a_pInstance, TUnk7F054400 *a_pData)
{
    TModel *pModel = a_pInstance->m_pModel;
    TSkeletonInstance *pSkeleton = a_pInstance->m_pSkeletonInstance;
    if (g_oTheApp.m_unk78 == 0)
        pSkeleton->UpdateState();
    a_pData->m_pModel->Unk7F05D988();
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TRenderContext *pContext = pRenderer->GetCurrentContext();
    pContext->m_pCurrentSkeletonInstance = pSkeleton;
    TModelLOD &rLOD = pModel->m_LODs[a_pInstance->m_iCurrentLOD];
    if (rLOD.iNumMeshes <= 0)
        return;

    {
        TMatrix44 mColour = lbl_8012EE50;
        TVector4 vAmbient;
        TUnk80195864 *pDefaults = lbl_80195864;
        TINT iAmbientR = BlendChannel(pDefaults->m_uiDest1, pDefaults->m_uiSource0, 24, 1.0f);
        TINT iAmbientG = BlendChannel(pDefaults->m_uiDest1, pDefaults->m_uiSource0, 16, 1.0f);
        TINT iAmbientB = BlendChannel(pDefaults->m_uiDest1, pDefaults->m_uiSource0, 8, 1.0f);
        TINT iSunR = BlendChannel(pDefaults->m_uiDest2, pDefaults->m_uiDest0, 24, 1.0f);
        TINT iSunG = BlendChannel(pDefaults->m_uiDest2, pDefaults->m_uiDest0, 16, 1.0f);
        TINT iSunB = BlendChannel(pDefaults->m_uiDest2, pDefaults->m_uiDest0, 8, 1.0f);

        AModelInstance *pInstance = a_pData->m_pModel;
        const TVector4 &rAmbient = pInstance->m_vUnk60;
        if (!(rAmbient.MagnitudeSq() <= lbl_801984F0)) {
            iAmbientR = (TINT)(rAmbient.x * 255.0f);
            iAmbientG = (TINT)(rAmbient.y * 255.0f);
            iAmbientB = (TINT)(rAmbient.z * 255.0f);
        }

        TBOOL bSun = TTRUE;
        pInstance = a_pData->m_pModel;
        const TVector4 &rSun = pInstance->m_vUnk80;
        if (!(rSun.MagnitudeSq() <= lbl_801984F0)) {
            iSunR = (TINT)(rSun.x * 255.0f);
            iSunG = (TINT)(rSun.y * 255.0f);
            iSunB = (TINT)(rSun.z * 255.0f);
            TMatrix44 mDirection = lbl_8012EE50;
            TVector4 vDirection = a_pData->m_pModel->m_vUnk70;
            vDirection.w = 0.0f;
            vDirection.Normalise();
            mDirection.AsBasisVector4(BASISVECTOR_RIGHT) = vDirection;
            pRenderer->SetLightDirectionMatrix(mDirection);
        } else {
            TUnk7F055728::Unk7F057650();
            bSun = TFALSE;
        }

        pInstance = a_pData->m_pModel;
        const TVector4 &rExtra = pInstance->m_vUnk50;
        if (!(rExtra.MagnitudeSq() <= lbl_801984F0)) {
            bSun = TTRUE;
            TINT iRed = TMath::Round(rExtra.x * 255.0f);
            TINT iGreen = TMath::Round(rExtra.y * 255.0f);
            TINT iBlue = TMath::Round(rExtra.z * 255.0f);
            iAmbientR += iRed;
            TMath::Clip(iAmbientR, 0, 255);
            iAmbientG += iGreen;
            TMath::Clip(iAmbientG, 0, 255);
            iAmbientB += iBlue;
            TMath::Clip(iAmbientB, 0, 255);
            iSunR += iRed;
            TMath::Clip(iSunR, 0, 255);
            iSunG += iGreen;
            TMath::Clip(iSunG, 0, 255);
            iSunB += iBlue;
            TMath::Clip(iSunB, 0, 255);
        }

        vAmbient.Set(iAmbientR, iAmbientG, iAmbientB, 0.0f);
        vAmbient.Multiply(1.0f / 255.0f);
        pContext->m_AmbientColor = vAmbient;
        if (bSun) {
            TVector4 &rColour = mColour.AsBasisVector4(BASISVECTOR_RIGHT);
            rColour.Set(iSunR, iSunG, iSunB, 0.0f);
            rColour.Multiply(1.0f / 255.0f);
            pRenderer->SetLightColourMatrix(mColour);
        }
    }

    if (lbl_80197308 == 0)
        lbl_80197308 = 1;

    if (a_pData) {
        TRenderContext *pCurrent = TRenderInterface::GetSingleton()->GetCurrentContext();
        lbl_8010D9D0 = pCurrent->m_oModelViewMatrix;
        TMatrix44 mScaled = lbl_8010D9D0;
        mScaled.Scale(*a_pData->m_pScale);
        pCurrent->SetModelViewMatrix(mScaled);
    }

    TBOOL bWorld = TFALSE;
    TBOOL bSkin = TFALSE;
    TBOOL bEffects = rLOD.ppMeshes[0]->IsExactly(&AFXMeshHAL::ms_oClass);
    if (rLOD.iNumMeshes != 0)
        bWorld = rLOD.ppMeshes[0]->IsExactly(&AWorldMeshHAL::ms_oClass);
    if (bWorld) {
        ((AWorldMeshHAL *)rLOD.ppMeshes[0])->m_bUnk18 |= 1;
    } else if (rLOD.ppMeshes[0]->IsExactly(&ASkinMeshHAL::ms_oClass)) {
        bSkin = TTRUE;
    } else if (rLOD.ppMeshes[0]->IsExactly(&AFXMeshHAL::ms_oClass)) {
        bEffects = TTRUE;
    }

    TINT iMaterial = a_pData->m_pModel->m_aiUnk98[4];
    for (TINT i = 0; i < rLOD.iNumMeshes; i++) {
        if (bSkin) {
            ASkinMeshHAL *pMesh = (ASkinMeshHAL *)rLOD.ppMeshes[i];
            TMaterial *pMaterial = pMesh->m_apMaterials[iMaterial];
            if (pMaterial)
                pMesh->m_pMaterial = pMaterial;
        } else if (bEffects) {
            AModelInstance *pInstance = a_pData->m_pModel;
            AFXMeshHAL *pMesh = (AFXMeshHAL *)rLOD.ppMeshes[i];
            TBOOL bBlend = TTRUE;
            if (pInstance->m_aiUnk98[4] == pInstance->m_aiUnk98[5])
                bBlend = TFALSE;
            if (bBlend) {
                AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)pMesh->m_apMaterials[iMaterial];
                TMaterial *pNext = pMesh->m_apMaterials[pInstance->m_aiUnk98[5]];
                if (pMaterial && pNext) {
                    pMaterial->m_pTextures[1] = pNext->m_pTextures[0];
                    pMaterial->m_fUnk98 = a_pData->m_pModel->m_fUnkB0;
                    pMesh->m_pMaterial = pMaterial;
                }
            } else {
                AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)pMesh->m_apMaterials[iMaterial];
                if (pMaterial) {
                    pMaterial->m_fUnk98 = 0.0f;
                    pMesh->m_pMaterial = pMaterial;
                }
            }
        }
        rLOD.ppMeshes[i]->Render();
    }

    if (a_pData)
        TRenderInterface::GetSingleton()->GetCurrentContext()->SetModelViewMatrix(lbl_8010D9D0);
}

AMultiViewportManager::AMultiViewportManager()
    : m_iUnk68(0), m_iUnk70(0)
{
    for (TINT i = 0; i < 4; i++) {
        m_apViewports[i] = TNULL;
        m_apCameras[i] = TNULL;
    }
}

inline AMultiViewportManager::~AMultiViewportManager() {}

void TMatrixStack::Unk7F055528()
{
    m_iTop = 0;
}

TMatrix44 &TMatrixStack::Top()
{
    return m_aMatrices[m_iTop];
}

void TMatrixStack::Unk7F055548(const TMatrix44 &a_rMatrix)
{
    m_iTop++;
    if (m_iTop <= 0x13)
        m_aMatrices[m_iTop] = a_rMatrix;
}

TMatrix44 *TMatrixStack::Pop()
{
    m_iTop--;
    if (m_iTop < 0)
        m_iTop = 0;
    return &m_aMatrices[m_iTop];
}

void AMultiViewportManager::Unk7F0551C0()
{
    for (TINT i = 0; i < m_iUnk68; i++) {
        delete m_apViewports[i];
        delete m_apCameras[i];
    }
    m_iUnk68 = 0;
    m_iUnk70 = 0;
}

void AMultiViewportManager::Unk7F055258()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    for (TINT i = 0; i < m_iUnk68; i++) {
        TViewport *pViewport = m_apViewports[i];
        TCameraObject *pCamera = m_apCameras[i];
        pViewport->AllowDepthClear(TTRUE);
        AFreeCamera *pFreeCamera = TUnk7F01FCE8::GetSingleton()->GetCamera(i);
        TMatrix44 oMatrix = pFreeCamera->GetMatrix();
        pViewport->m_pRenderCtx->m_pCamera = m_apCameras[i];
        oMatrix.SetTranslation(pFreeCamera->GetMatrix().GetTranslation());
        Unk7F055488(pCamera, oMatrix, *pFreeCamera);
        TRenderContext *pOldContext = pRenderer->GetCurrentContext();
        pRenderer->SetCurrentContext(pViewport->m_pRenderCtx);
        pRenderer->m_oMatrixStack.Unk7F055528();
        pRenderer->m_oMatrixStack.Top().Identity();
        pViewport->m_pRenderCtx->m_AmbientColor.Set(s_oAMultiViewportManagerColour.x, s_oAMultiViewportManagerColour.y,
                                                    s_oAMultiViewportManagerColour.z, 0.0f);
        pViewport->Begin();
        pCamera->Render();
        pRenderer->m_oMatrixStack.Unk7F055548(pViewport->m_pRenderCtx->m_oWorldViewMatrix);
        pViewport->m_pRenderCtx->m_pCamera = pCamera;
        lbl_801958A0->Unk7F05FE2C();
        ATerrainInterface::GetSingleton()->Unk7F046804();
        pRenderer->GetCurrentContext()->SetModelViewMatrix(pRenderer->GetCurrentContext()->m_oWorldViewMatrix);
        lbl_80195DF0->Unk7F21F6E0();
        pRenderer->m_oMatrixStack.Pop();
        pViewport->End();
    }
}

TINT AMultiViewportManager::Unk7F055480() const { return m_iUnk70; }

void AMultiViewportManager::Unk7F055488(TCameraObject *a_pCamera, const TMatrix44 &a_rMatrix,
                                        const AFreeCamera &a_rInfo)
{
    a_pCamera->SetProjectionCentreX(a_rInfo.m_oMatrix.m_fProjectionCentreX);
    a_pCamera->SetProjectionCentreY(a_rInfo.m_oMatrix.m_fProjectionCentreY);
    a_pCamera->SetFOV(a_rInfo.m_oMatrix.m_fFOV);
    a_pCamera->GetTransformObject().SetMatrix(a_rMatrix);
    a_pCamera->SetFar(160.0f);
    a_pCamera->SetNear(a_rInfo.m_oMatrix.m_fNear);
}

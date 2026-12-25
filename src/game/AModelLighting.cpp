// Unit 0x7F053798-0x7F054400: AModelLighting.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AMultiViewportManager.h"
#include "game/ATerrainInterface.h"
#include "game/AModelLighting.h"
#include "game/ASkinRenderData.h"
#include "game/AModelInstance.h"
#include "game/AModel.h"
#include "game/TModelSceneObjectView.h"
#include "game/AFXShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/ASkinMeshHAL.h"
#include "game/ALightingData.h"
#include "game/TUnk7F055258.h"
#include "game/AApplication.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AFreeCamera.h"
#include "toshi/TMath.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TTransformObject.h"
#include "toshi/TSkeleton.h"
#include "toshi/TVector4.h"
#include "toshi/TRenderContext.h"
#include "toshi/TMesh.h"
#include "toshi/TModel.h"

// Other units' functions and data, kept under the original's names.
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");

extern const TFLOAT g_fEpsilon __asm__("g_fEpsilon");

extern TINT lbl_80197304 __asm__("lbl_80197304");

extern TINT lbl_80197308 __asm__("lbl_80197308");

extern ALightingData *g_pLightingData __asm__("g_pLightingData");

extern AModelManager *g_pModelManager __asm__("g_pModelManager");

extern AParticleManager *g_pParticleManager __asm__("g_pParticleManager");

extern TMatrix44 lbl_8010D990 __asm__("lbl_8010D990");

extern TMatrix44 lbl_8010D9D0 __asm__("lbl_8010D9D0");

extern TMatrix44 lbl_8012EE50 __asm__("lbl_8012EE50");

extern TMaterial *g_pSkinMaterial __asm__("g_pSkinMaterial");

TFLOAT Unk7F312088(TFLOAT a_fValue) __asm__("fn_7F312088");

void ForEachModel(void *, void (*)(AModel *)) __asm__("ForEachModel__13AModelManagerPFP6AModel_v");

template <> AModelLighting *TSingleton<AModelLighting>::ms_pSingleton = TNULL;
TFLOAT lbl_80195848 = 1.0f;

// The viewfinder.
AModelLighting::AModelLighting(TINT a_iUnk04, TINT a_iUnk08)
{
    m_iMaxLights = a_iUnk08;
    m_iUnk04 = a_iUnk04;
    m_iUnk0C = 0;
    m_iNumLights = 0;
    m_fUnk18 = 1.0f;
    m_pLightColours = new TVector4[m_iUnk04];
    m_pUnk14 = (TUnk7F054460 *)TMalloc(m_iUnk04 * 4);
    m_pLights = new TUnk7F053E80[m_iMaxLights];
}

void AModelLighting::Destruct(TINT a_iUnk)
{
    if (m_pLightColours)
        TFree(m_pLightColours);
    if (m_pUnk14)
        TFree(m_pUnk14);
    if (m_pLights)
        TFree(m_pLights);
    ms_pSingleton = TNULL;
    if (a_iUnk & 1)
        TFree(this);
}

void AModelLighting::AddLight(TINT a_iUnk, TFLOAT a_fUnk, const TVector4 &a_rVec,
                               TUINT8 a_ucUnk1, TUINT8 a_ucUnk2, TUINT8 a_ucUnk3)
{
    if (m_iNumLights < m_iMaxLights) {
        TUnk7F053E80 *p = &m_pLights[m_iNumLights];
        m_iNumLights++;
        p->SetUp(a_iUnk, a_fUnk, a_rVec, a_ucUnk1, a_ucUnk2, a_ucUnk3);
    }
}

void AModelLighting::ClearLights()
{
    m_iUnk0C = 0;
    m_iNumLights = 0;
}

void AModelLighting::UpdateModels()
{
    ForEachModel(g_pModelManager, LightModelCallback);
}

// Stand-ins for the constants of two functions stripped from the retail build.
static TSTRIPPED void AModelLighting_StrippedRemap(TFLOAT *a_pValues)
{
    a_pValues[0] = 2.0f;
    a_pValues[1] = -1.0f;
    a_pValues[2] = 1.0f;
    a_pValues[3] = 0.0f;
}

static TSTRIPPED void AModelLighting_StrippedHalf(TFLOAT *a_pValues)
{
    a_pValues[0] = 0.5f;
    a_pValues[1] = 0.0f;
}

void AModelLighting::LightInstance(AModelInstance *a_pObject)
{
    TFLOAT fBestSun = g_fMaxFloat;
    TVector4 vPos;
    TINT i = 0;
    a_pObject->Unk7F05BF24Out(vPos);
    TINT iAmbient = -1;
    TINT iSun = -1;
    TFLOAT fBestAmbient = fBestSun;

    for (; i < m_iNumLights; i++) {
        switch (m_pLights[i].m_iUnk18) {
        case 0: {
            TFLOAT fDistSq = TVector4::DistanceSq(m_pLights[i].m_vec00, vPos);
            TFLOAT fRange = m_pLights[i].m_fUnk10;
            if (fDistSq <= fRange * fRange && fDistSq < fBestAmbient) {
                fBestAmbient = fDistSq;
                iAmbient = i;
            }
            break;
        }
        case 1: {
            TFLOAT fDistSq = TVector4::DistanceSq(m_pLights[i].m_vec00, vPos);
            TFLOAT fRange = m_pLights[i].m_fUnk10;
            if (fDistSq <= fRange * fRange && fDistSq < fBestSun) {
                fBestSun = fDistSq;
                iSun = i;
            }
            break;
        }
        }
    }

    if (iAmbient >= 0) {
        TUINT8 uiRed, uiGreen, uiBlue;
        m_pLights[iAmbient].GetColourAt(vPos, Unk7F312088(fBestAmbient), uiRed, uiGreen, uiBlue);
        a_pObject->SetAmbientColour(TVector4(uiRed * (1.0f / 255.0f), uiGreen * (1.0f / 255.0f), uiBlue * (1.0f / 255.0f), 1.0f));
    } else {
        a_pObject->m_vAmbientColour = TVector4::VEC_ZERO;
    }
    if (iSun >= 0) {
        TVector4 vDir;
        TUINT8 uiRed, uiGreen, uiBlue;
        m_pLights[iSun].BlendWithGlobal(vPos, Unk7F312088(fBestSun), uiRed, uiGreen, uiBlue, vDir);
        TVector4 vColour(uiRed * (1.0f / 255.0f), uiGreen * (1.0f / 255.0f), uiBlue * (1.0f / 255.0f), 1.0f);
        a_pObject->SetUnk70(vDir);
        a_pObject->SetUnk80(vColour);
    } else {
        a_pObject->m_vSunDirection = TVector4::VEC_ZERO;
        a_pObject->m_vSunColour = TVector4::VEC_ZERO;
    }
}

// The model manager calls this for every model: each shown instance gets
// the float at 0x8C of its transform object, then goes to the viewfinder
// (flag 0x40) or has its three vectors cleared.
void AModelLighting::LightModelCallback(AModel *a_pModel)
{
    AModel::RefVector::Iterator itEnd = a_pModel->m_oRefs.End();
    // DEADLOCAL: 16 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TVector4 vUnused;
    for (AModel::RefVector::Iterator it = a_pModel->m_oRefs.Begin(); it != itEnd; ++it) {
        AModelInstance *pInstance = it.Value();
        if (pInstance->m_iFlags & 1) {
            pInstance->m_pSceneObject->m_fUnk8C = lbl_80195848;
            TBOOL bFlag = TTRUE;
            if (!(pInstance->m_iFlags & 0x40))
                bFlag = TFALSE;
            if (bFlag) {
                ms_pSingleton->LightInstance(pInstance);
            } else {
                pInstance->m_vSunDirection = TVector4::VEC_ZERO;
                pInstance->m_vSunColour = TVector4::VEC_ZERO;
                pInstance->m_vAmbientColour = TVector4::VEC_ZERO;
            }
        }
    }
}

// The 0x20-byte camera descriptions.
void TUnk7F053E80::SetUp(TINT a_iUnk18, TFLOAT a_fUnk10, const TVector4 &a_rVec,
                                TUINT8 a_ucUnk14, TUINT8 a_ucUnk15, TUINT8 a_ucUnk16)
{
    m_vec00 = a_rVec;
    m_fUnk10 = a_fUnk10;
    m_aUnk14[0] = a_ucUnk14;
    m_aUnk14[1] = a_ucUnk15;
    m_aUnk14[2] = a_ucUnk16;
    m_iUnk18 = a_iUnk18;
}

void TUnk7F053E80::GetColourAt(const TVector4 &a_rPos, TFLOAT a_fDistance, TUINT8 &a_ruRed, TUINT8 &a_ruGreen,
                               TUINT8 &a_ruBlue)
{
    TFLOAT fNear = m_fUnk10 * 0.5f;
    TFLOAT fBlend = 1.0f;
    if (a_fDistance > fNear) {
        TFLOAT fRange = m_fUnk10 - fNear;
        fBlend = (m_fUnk10 - a_fDistance) / fRange;
    }
    TFLOAT fInvBlend = 1.0f - fBlend;
    a_ruRed = (TINT)(m_aUnk14[0] * fBlend) + (TINT)(fInvBlend * g_pLightingData->m_aucSource0[0]);
    a_ruGreen = (TINT)(m_aUnk14[1] * fBlend) + (TINT)(fInvBlend * g_pLightingData->m_aucSource0[1]);
    a_ruBlue = (TINT)(m_aUnk14[2] * fBlend) + (TINT)(fInvBlend * g_pLightingData->m_aucSource0[2]);
}

void TUnk7F053E80::BlendWithGlobal(const TVector4 &a_rVec, TFLOAT a_fUnk, TUINT8 &a_ruc0,
                                TUINT8 &a_ruc1, TUINT8 &a_ruc2, TVector4 &a_rOut)
{
    TFLOAT fBlend = 1.0f - (a_fUnk / m_fUnk10 - 0.5f) * 2.0f;
    TMath::Clip(fBlend, 0.0f, 1.0f);
    TFLOAT fInvBlend = 1.0f - fBlend;
    a_ruc0 = (TINT)(m_aUnk14[0] * fBlend) + (TINT)(fInvBlend * g_pLightingData->m_aucDest0[0]);
    a_ruc1 = (TINT)(m_aUnk14[1] * fBlend) + (TINT)(fInvBlend * g_pLightingData->m_aucDest0[1]);
    a_ruc2 = (TINT)(m_aUnk14[2] * fBlend) + (TINT)(fInvBlend * g_pLightingData->m_aucDest0[2]);

    TVector4 vDir = m_vec00 - a_rVec;
    vDir /= a_fUnk;
    TVector4 vSun = g_pLightingData->m_vNormal;
    vSun.Normalise();
    a_rOut = vDir * fBlend + vSun * (1.0f - fBlend);
    a_rOut.Normalise();
}

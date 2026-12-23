// Unit 0x7F053798-0x7F054400: TUnk7F053798.
#include <new>
#include "toshi/TRenderName.h"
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

TFLOAT Unk7F312088(TFLOAT a_fValue) __asm__("fn_7F312088");

void Unk7F05FF4C(void *, void (*)(TUnk7F05ABDC *)) __asm__("Unk7F05FF4C__12TUnk7F05EF50PFP12TUnk7F05ABDC_v");

template <> TUnk7F053798 *TSingleton<TUnk7F053798>::ms_pSingleton = TNULL;
TFLOAT lbl_80195848 = 1.0f;
// The word after it is 0 and nothing reads it: its type is a guess.
TFLOAT lbl_8019584C = 0.0f;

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

// Stand-ins for the constants of two functions stripped from the retail build.
static TSTRIPPED void TUnk7F053798_StrippedRemap(TFLOAT *a_pValues)
{
    a_pValues[0] = 2.0f;
    a_pValues[1] = -1.0f;
    a_pValues[2] = 1.0f;
    a_pValues[3] = 0.0f;
}

static TSTRIPPED void TUnk7F053798_StrippedHalf(TFLOAT *a_pValues)
{
    a_pValues[0] = 0.5f;
    a_pValues[1] = 0.0f;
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
        a_pObject->SetUnk60(TVector4(uiRed * (1.0f / 255.0f), uiGreen * (1.0f / 255.0f), uiBlue * (1.0f / 255.0f), 1.0f));
    } else {
        a_pObject->m_vUnk60 = TVector4::VEC_ZERO;
    }
    if (iSun >= 0) {
        TVector4 vDir;
        TUINT8 uiRed, uiGreen, uiBlue;
        m_pUnk1C[iSun].Unk7F054054(vPos, Unk7F312088(fBestSun), uiRed, uiGreen, uiBlue, vDir);
        TVector4 vColour(uiRed * (1.0f / 255.0f), uiGreen * (1.0f / 255.0f), uiBlue * (1.0f / 255.0f), 1.0f);
        a_pObject->SetUnk70(vDir);
        a_pObject->SetUnk80(vColour);
    } else {
        a_pObject->m_vUnk70 = TVector4::VEC_ZERO;
        a_pObject->m_vUnk80 = TVector4::VEC_ZERO;
    }
}

// The model manager calls this for every model: each shown instance gets
// the float at 0x8C of its transform object, then goes to the viewfinder
// (flag 0x40) or has its three vectors cleared.
void TUnk7F053798::Unk7F053CF8(TUnk7F05ABDC *a_pModel)
{
    TUnk7F05ABDC::RefVector::Iterator itEnd = a_pModel->m_oRefs.End();
    // DEADLOCAL: 16 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TVector4 vUnused;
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
    vDir /= a_fUnk;
    TVector4 vSun = lbl_80195864->m_vNormal;
    vSun.Normalise();
    a_rOut = vDir * fBlend + vSun * (1.0f - fBlend);
    a_rOut.Normalise();
}

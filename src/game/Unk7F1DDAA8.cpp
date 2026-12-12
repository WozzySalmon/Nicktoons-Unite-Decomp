// Unit 0x7F1DDAA8-0x7F1DE9D0: TUnk7F1DDAA8Aim, an aiming effect (include/game/TUnk7F1D9410.h).
// Split from the old game/Unk7F1D9410.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F05EF50.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/ARandom.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk7F1D9410.h"
#include "game/TUnk7F1DB3D8.h"
#include "game/ANTCharEntity.h"
#include "game/AWalker.h"
#include "game/AWalkerSchedule.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"

extern T2GlobalAllocator lbl_80197624;
extern TPString8 lbl_80196FAC __asm__("lbl_80196FAC");
extern TPString8 lbl_80196FB0 __asm__("lbl_80196FB0");
extern TPString8 lbl_80196FB4 __asm__("lbl_80196FB4");
extern TPString8 lbl_80196FB8 __asm__("lbl_80196FB8");
extern TPString8 lbl_80196FBC __asm__("lbl_80196FBC");
extern TUnk8019599C *lbl_8019599C __asm__("lbl_8019599C");
extern const TFLOAT lbl_8009AC5C;
extern TPString8 lbl_80197118 __asm__("lbl_80197118");
extern TPString8 lbl_80197184 __asm__("lbl_80197184");
extern TPString8 lbl_80197188 __asm__("lbl_80197188");
extern TPString8 lbl_8019718C __asm__("lbl_8019718C");
extern TPString8 lbl_80197190 __asm__("lbl_80197190");
extern TPString8 lbl_801971F4 __asm__("lbl_801971F4");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
void Unk7F05D374(AModelInstance *a_pModel) __asm__("Unk7F05D374__14AModelInstance");
extern const TFLOAT lbl_801984D0;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");
extern const TFLOAT lbl_801984CC;

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

TUnk7F1DDAA8Aim::TUnk7F1DDAA8Aim()
    : m_pTarget(TNULL)
{
    m_iUnk6C = 0;
    m_fUnk70 = -1.0f;
}

void TUnk7F1DDAA8Aim::Unk7F1DDB58(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                                  TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
{
    m_oEffect.Set(a_rEffectName, a_f1, a_f2);
    m_fUnk78 = a_f3;
    for (TINT i = 0; i < 3; i++) {
        m_aoModels[i][0] = lbl_801958A0->Unk7F05F25C(a_rName1);
        m_aoModels[i][1] = lbl_801958A0->Unk7F05F25C(a_rName2);
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->Unk7F05C010(0);
            m_aoModels[i][j]->m_uiUnk14 |= 0x10;
            m_aoModels[i][j]->Unk7F05C808();
            m_aoModels[i][j]->Unk7F05CEC8(0, 0);
            m_aoModels[i][j]->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk98));
        }
    }
}

TUnk7F1DDAA8Aim::~TUnk7F1DDAA8Aim()
{
    for (TINT i = 0; i < 3; i++) {
        for (TINT j = 0; j < 2; j++) {
            AModelInstance *pModel = m_aoModels[i][j];
            if (pModel != TNULL) {
                m_aoModels[i][j] = TNULL;
                lbl_801958A0->Unk7F05F410(pModel);
            }
        }
    }
}

void TUnk7F1DDAA8Aim::Unk7F1DDF50(const TVector4 &a_rPos, ANTWorldEntity *a_pTarget)
{
    m_pTarget = a_pTarget;
    m_fUnk70 = 0.25f;
    m_iUnk6C = 1;
    TVector4 vTarget = a_pTarget->m_vTranslation;
    TFLOAT fHeight = a_rPos.y;
    TMath::Clip(fHeight, vTarget.y - (a_pTarget->Unk7F084640()->y * 2.0f), vTarget.y);
    m_vUnk80 = a_rPos;
    vTarget.y = fHeight;
    TVector4 vDirection = vTarget - a_rPos;
    TFLOAT fLength = vDirection.Magnitude();
    m_iCount = TMath::FloorToInt(fLength * 0.33333334f);
    if (m_iCount == 0)
        m_iCount = 1;
    else if (m_iCount > 3)
        m_iCount = 3;
    vDirection.Multiply(1.0f / fLength);
    TMatrix44 mTransform = TMatrix44::IDENTITY;
    mTransform.Unk7F2933F8(vDirection, TVector4::VEC_NEGY);
    *(TVector4 *)&mTransform.m_f41 = a_rPos;
    for (TINT i = 0; i < m_iCount; i++) {
        TVector4 vScale(1.0f, 0.0001f, 1.0f, 1.0f);
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->SetUnk20(vScale);
            m_aoModels[i][j]->Unk7F05D584(vDirection);
            m_aoModels[i][j]->Unk7F05BBDC(mTransform);
            m_aoModels[i][j]->Unk7F05C010(1);
            m_aoModels[i][j]->Unk7F05C5A0(0.0f);
        }
    }
}

void TUnk7F1DDAA8Aim::Unk7F1DE254(const TVector4 &a_rPos, TFLOAT a_fDeltaTime)
{
    if (m_iUnk6C == 0)
        return;
    m_fUnk70 -= a_fDeltaTime;
    switch (m_iUnk6C) {
    case 1:
        if (!(m_fUnk70 > 0.0f)) {
            m_iUnk6C = 2;
            m_fUnk70 = m_fUnk78;
            TVector4 vTarget = m_pTarget->m_vTranslation;
            TFLOAT fHeight = a_rPos.y;
            TFLOAT fExtent = m_pTarget->Unk7F084640()->y;
            TMath::Clip(fHeight, vTarget.y - (fExtent + fExtent), vTarget.y);
            vTarget.y = fHeight;
            TVector4 vDirection = vTarget - a_rPos;
            TFLOAT fLength = vDirection.Magnitude();
            vDirection.Multiply(1.0f / fLength);
            TVector4 vPosition;
            if (m_pTarget->m_pUnk20->Unk7F068684(a_rPos, vDirection, fLength, 2) == 1) {
                TVector4 vScaled = vDirection * fLength;
                TVector4 vHit = a_rPos + vScaled;
                vPosition = vHit;
            } else {
                vPosition = vTarget;
            }
            vDirection.Set(-vDirection.x, -vDirection.y, -vDirection.z, vDirection.w);
            m_oEffect.Init(vPosition, vDirection, 0);
        }
        break;
    case 2:
        if (!(m_fUnk70 > 0.0f)) {
            m_iUnk6C = 3;
            m_fUnk70 = 0.25f;
            m_oEffect.Stop();
        }
        break;
    default:
        if (!(m_fUnk70 > 0.0f)) {
            m_iUnk6C = 0;
            for (TINT i = 0; i < 3; i++) {
                m_aoModels[i][0]->Unk7F05C010(0);
                m_aoModels[i][1]->Unk7F05C010(0);
            }
            return;
        }
        break;
    }

    Unk7F1DE668(a_rPos, a_fDeltaTime);
    switch (m_iUnk6C) {
    case 1: {
        TFLOAT fFade = 1.0f - m_fUnk70 * 4.0f;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->Unk7F05C5A0(fFade);
            m_aoModels[i][1]->Unk7F05C5A0(fFade);
        }
        break;
    }
    case 2:
        m_oEffect.Update(a_fDeltaTime);
        break;
    default: {
        TFLOAT fFade = m_fUnk70 * 4.0f;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->Unk7F05C5A0(fFade);
            m_aoModels[i][1]->Unk7F05C5A0(fFade);
        }
        break;
    }
    }
}

// The two stretch weights (.sdata2: a file-level table; a function-local
// one would also leave its initialiser in .rodata).
static const TFLOAT s_afUnk7F1DDAA8Weights[2] = {0.5f, 1.0f};

void TUnk7F1DDAA8Aim::Unk7F1DE668(const TVector4 &a_rPos, TFLOAT a_fDeltaTime)
{
    TVector4 vTarget = m_pTarget->m_vTranslation;
    TFLOAT fHeight = a_rPos.y;
    TMath::Clip(fHeight, vTarget.y - (m_pTarget->Unk7F084640()->y * 2.0f), vTarget.y);
    vTarget.y = fHeight;
    TVector4 vDirection = vTarget - a_rPos;
    TFLOAT fLength = vDirection.Magnitude();
    vDirection.Normalise();
    TFLOAT fStretch = fLength / (TFLOAT)m_iCount * 0.33333334f;
    for (TINT i = 0; i < 2; i++) {
        m_aoValues[i].Set(s_afUnk7F1DDAA8Weights[i] / fStretch, 0.0f);
        m_aoValues[i].Unk7F1F6ED4(a_fDeltaTime);
    }
    for (TINT i = 0; i < m_iCount; i++) {
        TFLOAT fMin = 0.0001f;
        TVector4 vScale(1.0f, TMath::Max(fMin, fStretch), 1.0f, 1.0f);
        TVector4 vPosition;
        vPosition.Lerp4(a_rPos, vTarget, (TFLOAT)i / (TFLOAT)m_iCount);
        TUnk7F1F6E64 *pValue = m_aoValues;
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->SetUnk20(vScale);
            m_aoModels[i][j]->Unk7F05D584(vDirection);
            m_aoModels[i][j]->Unk7F05BEC0(vPosition);
            m_aoModels[i][j]->Unk7F05CFAC(pValue->m_fUnk0, 0, pValue->m_fUnk4, 0);
            pValue++;
        }
    }
}

void TUnk7F1DDAA8Aim::Unk7F1DE964()
{
    for (TINT i = 0; i < m_iCount; i++) {
        for (TINT j = 0; j < 2; j++)
            m_aoModels[i][j]->Unk7F05D8B4();
    }
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT Unk7F1DDAA8_StrippedConstant()
{
    return -1.0f;
}

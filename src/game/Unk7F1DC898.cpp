// Unit 0x7F1DC898-0x7F1DDAA8: TUnk7F1DC898Beam, the beam effect (include/game/AShadowManager.h).
// Split from the old game/Unk7F1D9410.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AGameplayData.h"
#include "game/AModelManager.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/ARandom.h"
#include "game/APlayerManager.h"
#include "game/ABossData.h"
#include "game/AShadowManager.h"
#include "game/AWalkerGrabBeam.h"
#include "game/ANTCharEntity.h"
#include "game/AWalker.h"
#include "game/AWalkerSchedule.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/ACollisionManager2.h"
#include "game/TUnk7F063540.h"

extern T2GlobalAllocator lbl_80197624;
extern TPString8 lbl_80196FAC __asm__("lbl_80196FAC");
extern TPString8 lbl_80196FB0 __asm__("lbl_80196FB0");
extern TPString8 lbl_80196FB4 __asm__("lbl_80196FB4");
extern TPString8 lbl_80196FB8 __asm__("lbl_80196FB8");
extern TPString8 lbl_80196FBC __asm__("lbl_80196FBC");
extern AGameplayData *lbl_8019599C __asm__("lbl_8019599C");
extern const TFLOAT lbl_8009AC5C;
extern TPString8 lbl_80197118 __asm__("lbl_80197118");
extern TPString8 lbl_80197184 __asm__("lbl_80197184");
extern TPString8 lbl_80197188 __asm__("lbl_80197188");
extern TPString8 lbl_8019718C __asm__("lbl_8019718C");
extern TPString8 lbl_80197190 __asm__("lbl_80197190");
extern TPString8 lbl_801971F4 __asm__("lbl_801971F4");
extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");
void SetMaterialFlag8(AModelInstance *a_pModel) __asm__("SetMaterialFlag8__14AModelInstance");
extern const TFLOAT lbl_801984D0;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");
extern const TFLOAT lbl_801984CC;

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

TUnk7F1DC898Beam::TUnk7F1DC898Beam()
    : m_pOwner(TNULL)
{
    m_fUnk70 = -1.0f;
    m_iUnk6C = 0;
    m_pSystem74 = TNULL;
    m_pSystem78 = TNULL;
    m_iUnkB0 = 1;
}

void TUnk7F1DC898Beam::Create(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
{
    m_oEffect.Set(lbl_8019718C, lbl_80197188, 1.0f, 2.0f);
    m_fUnk7C = a_f1;
    m_fUnk80 = a_f2;
    m_fUnk84 = a_f3;
    for (TINT i = 0; i < 3; i++) {
        {
            AModelManager *pManager = lbl_801958A0;
            TString8 oName("fx_laserbeam", 0);
            m_aoModels[i][0] = pManager->CreateInstance(oName);
        }
        {
            AModelManager *pManager = lbl_801958A0;
            TString8 oName("fx_laserbeamadd", 0);
            m_aoModels[i][1] = pManager->CreateInstance(oName);
        }
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->SetVisible(0);
            m_aoModels[i][j]->m_uiUnk14 |= 0x10;
            m_aoModels[i][j]->SetBlendModeAlpha();
            m_aoModels[i][j]->SetUVWrap(0, 0);
            m_aoModels[i][j]->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, AGameplayData::ms_pSingleton->m_pUnk08->m_fUnk98));
        }
    }
    m_pOwner = TNULL;
    m_iUnkB0 = a_iUnk;
}

TUnk7F1DC898Beam::~TUnk7F1DC898Beam()
{
    for (TINT i = 0; i < 3; i++) {
        for (TINT j = 0; j < 2; j++) {
            if (m_aoModels[i][j]) {
                AModelInstance *pModel = m_aoModels[i][j].Get();
                m_aoModels[i][j] = TNULL;
                lbl_801958A0->DestroyInstance(pModel);
            }
        }
    }
    StopHitEffects();
}

void TUnk7F1DC898Beam::Fire(const TVector4 &a_rStart, const TVector4 &a_rEnd)
{
    m_vUnkA0 = a_rEnd;
    m_iUnk6C = 1;
    m_fUnk70 = m_fUnk7C;
    m_vUnk90 = a_rStart;
    TVector4 vDirection = m_vUnkA0 - a_rStart;
    TFLOAT fLength = vDirection.Magnitude();
    m_iCount = TMath::FloorToInt(fLength * 0.33333334f);
    if (m_iCount == 0)
        m_iCount = 1;
    else if (m_iCount > 3)
        m_iCount = 3;
    vDirection.Multiply(1.0f / fLength);
    TMatrix44 mTransform = TMatrix44::IDENTITY;
    mTransform.LookAtDirection(vDirection, TVector4::VEC_NEGY);
    *(TVector4 *)&mTransform.m_f41 = a_rStart;
    for (TINT i = 0; i < m_iCount; i++) {
        TVector4 vScale(1.0f, 0.0001f, 1.0f, 1.0f);
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->SetUnk20(vScale);
            m_aoModels[i][j]->SetBillboardUp(vDirection);
            m_aoModels[i][j]->SetMatrix(mTransform);
            m_aoModels[i][j]->SetVisible(1);
            m_aoModels[i][j]->SetOpacity(0.0f);
        }
    }
}

void TUnk7F1DC898Beam::Update(const TVector4 &a_rStart, TFLOAT a_fDeltaTime)
{
    if (m_iUnk6C == 0)
        return;
    TVector4 vDirection = m_vUnkA0 - a_rStart;
    TFLOAT fLength = vDirection.Magnitude();
    if (fLength == 0.0f)
        return;
    vDirection.Multiply(1.0f / fLength);

    void *pFilter = TNULL;
    if (m_pOwner != TNULL)
        pFilter = ((ANTWorldEntity *)m_pOwner)->m_pUnk20;
    TVector4 vHitPosition;
    ACollisionHitList oHits;
    TUnk7F063540WaterBombResult *pHit = (TUnk7F063540WaterBombResult *)ACollisionManager2::ms_pSingleton->CollideRay(
        a_rStart, vDirection, fLength, &oHits, pFilter, TNULL, 0, -0x93, 0x27);
    if (pHit != TNULL && (TUINT)(pHit->m_iUnk3C - 1) <= 1U) {
        vHitPosition = a_rStart + vDirection * fLength;
        ANTCharEntity *pEntity = (ANTCharEntity *)((TUINT8 *)pHit->m_pUnk34 - 0x18);
        pEntity->HandleMessage(static_cast<TObject *>((ANTWorldEntity *)m_pOwner), 0x60, &vHitPosition);
    }

    m_fUnk70 -= a_fDeltaTime;
    switch (m_iUnk6C) {
    case 1:
        if (m_fUnk70 <= 0.0f) {
            m_iUnk6C = 2;
            m_fUnk70 = m_fUnk80;
            m_oEffect.Init(m_vUnkA0, TVector4::VEC_NEGY, 1);
            TVector4 vPosition = m_vUnkA0;
            vPosition.y += -0.02f;
            m_pSystem74 = AParticleManager::ms_pSingleton->StartEffect(lbl_80197190, vPosition, TVector4::VEC_NEGY, TTRUE);
            if (m_iUnkB0 == 1)
                m_pSystem78 = AParticleManager::ms_pSingleton->StartEffect(lbl_80197184, vPosition, TVector4::VEC_NEGY, TTRUE);
            else
                m_pSystem78 = TNULL;
        }
        break;
    case 2:
        if (m_fUnk70 <= 0.0f) {
            m_iUnk6C = 3;
            m_fUnk70 = m_fUnk84;
        }
        MoveHitEffects();
        break;
    default:
        if (m_fUnk70 <= 0.0f) {
            m_iUnk6C = 0;
            for (TINT i = 0; i < 3; i++) {
                m_aoModels[i][0]->SetVisible(0);
                m_aoModels[i][1]->SetVisible(0);
            }
            StopHitEffects();
            return;
        }
        MoveHitEffects();
        break;
    }

    StretchModels(a_rStart, a_fDeltaTime);
    switch (m_iUnk6C) {
    case 1: {
        TFLOAT fFade = 1.0f - m_fUnk70 / m_fUnk7C;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->SetOpacity(fFade);
            m_aoModels[i][1]->SetOpacity(fFade);
        }
        break;
    }
    case 2:
        m_oEffect.Update(a_fDeltaTime);
        break;
    default: {
        TFLOAT fFade = m_fUnk70 / m_fUnk84;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->SetOpacity(fFade);
            m_aoModels[i][1]->SetOpacity(fFade);
        }
        m_oEffect.Update(a_fDeltaTime);
        break;
    }
    }
}

// The two stretch weights (.sdata2: a file-level table; a function-local
// one would also leave its initialiser in .rodata).
static const TFLOAT s_afUnk7F1DC898Weights[2] = {1.0f, 2.0f};

void TUnk7F1DC898Beam::StretchModels(const TVector4 &a_rStart, TFLOAT a_fDeltaTime)
{
    if (m_vUnkA0 == a_rStart) {
        TVector4 vScale(1.0f, 0.0001f, 1.0f, 1.0f);
        for (TINT i = 0; i < m_iCount; i++) {
            for (TINT j = 0; j < 2; j++)
                m_aoModels[i][j]->m_vUnk20 = vScale;
        }
        return;
    }
    TVector4 vDirection = m_vUnkA0 - a_rStart;
    TFLOAT fLength = vDirection.Magnitude();
    vDirection.Normalise();
    TFLOAT fStretch = fLength / (TFLOAT)m_iCount * 0.33333334f;
    for (TINT i = 0; i < 2; i++) {
        m_aoValues[i].Set(s_afUnk7F1DC898Weights[i] / fStretch, 0.0f);
        m_aoValues[i].Update(a_fDeltaTime);
    }
    for (TINT i = 0; i < m_iCount; i++) {
        TFLOAT fMin = 0.0001f;
        TVector4 vScale(1.0f, TMath::Max(fMin, fStretch), 1.0f, 1.0f);
        TVector4 vPosition;
        vPosition.Lerp4(a_rStart, m_vUnkA0, (TFLOAT)i / (TFLOAT)m_iCount);
        TUnk7F1F6E64 *pValue = m_aoValues;
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->SetUnk20(vScale);
            m_aoModels[i][j]->SetBillboardUp(vDirection);
            m_aoModels[i][j]->SetPosition(vPosition);
            m_aoModels[i][j]->SetFXMeshValues(pValue->m_fUnk0, 0, pValue->m_fUnk4, 0);
            pValue++;
        }
    }
}

void TUnk7F1DC898Beam::UpdateBillboards()
{
    for (TINT i = 0; i < m_iCount; i++) {
        for (TINT j = 0; j < 2; j++)
            m_aoModels[i][j]->UpdateBillboard();
    }
}

void TUnk7F1DC898Beam::StopHitEffects()
{
    m_oEffect.Stop();
    if (m_pSystem74 != TNULL) {
        m_pSystem74->StopEmitting(0, 1);
        m_pSystem74 = TNULL;
    }
    if (m_pSystem78 != TNULL) {
        m_pSystem78->StopEmitting(0, 1);
        m_pSystem78 = TNULL;
    }
}

void TUnk7F1DC898Beam::MoveHitEffects()
{
    m_oEffect.SetPosition(m_vUnkA0);
    TVector4 vPosition = m_vUnkA0;
    AParticleSystemGeneric *pSystem74 = m_pSystem74;
    vPosition.y += -0.02f;
    if (pSystem74 != TNULL)
        pSystem74->m_vPosition = vPosition;
    if (m_pSystem78 != TNULL)
        m_pSystem78->m_vPosition = vPosition;
}

void TUnk7F1DC898Beam::Stop()
{
    m_iUnk6C = 0;
    m_fUnk70 = 0.0f;
    for (TINT i = 0; i < 3; i++) {
        m_aoModels[i][0]->SetVisible(0);
        m_aoModels[i][1]->SetVisible(0);
    }
    m_oEffect.Stop();
    StopHitEffects();
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT Unk7F1DC898_StrippedConstant()
{
    return -1.0f;
}

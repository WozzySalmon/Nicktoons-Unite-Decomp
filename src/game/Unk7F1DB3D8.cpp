// Unit 0x7F1DB3D8-0x7F1DC898: AWalkerGrabBeam (include/game/AShadowManager.h).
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

static inline TBOOL HitIsCharacter(TUnk7F063540WaterBombResult *a_pHit)
{
    if (a_pHit == TNULL)
        return 0;
    TClass *pClass = &ANTCharEntity::ms_oClass;
    return a_pHit->m_pUnk34->GetClass()->IsA(pClass);
}

AWalkerGrabBeam::AWalkerGrabBeam(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                           TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
    : m_pOwner(TNULL)
    , m_oEffect(a_rEffectName, a_f1, a_f2, (a_f3 + 0.25f + 0.25f) * 0.33333334f)
    , m_iUnk7C(0)
    , m_fUnk80(-1.0f)
    , m_iUnk84(0)
    , m_fUnk88(a_f3)
{
    m_aoModels[0] = lbl_801958A0->CreateInstance(a_rName1);
    m_aoModels[1] = lbl_801958A0->CreateInstance(a_rName2);
    for (TINT i = 0; i < 2; i++) {
        m_aoModels[i]->SetVisible(0);
        m_aoModels[i]->m_uiUnk14 |= 0x10;
        m_aoModels[i]->SetBlendModeAlpha();
        m_aoModels[i]->SetUVWrap(0, 0);
        m_aoModels[i]->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, g_pUnk80195B1C->m_pUnk8->m_fUnk00));
    }
    {
        AModelManager *pManager = lbl_801958A0;
        TString8 oName("fx_glowgreen", 0);
        m_oEnd = pManager->CreateInstance(oName);
    }
    m_oEnd->SetVisible(0);
    m_oEnd->m_uiUnk14 |= 0x10;
    m_oEnd->SetBlendModeAlpha();
    m_oEnd->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 1.0f));
    m_oEnd->m_vUnk20 = TVector4(1.0f, 0.4f, 1.0f, 1.0f);
}

AWalkerGrabBeam::~AWalkerGrabBeam()
{
    if (m_oEnd != TNULL) {
        AModelInstance *pModel = m_oEnd;
        m_oEnd = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
    for (TINT i = 0; i < 2; i++) {
        AModelInstance *pModel = m_aoModels[i];
        if (pModel != TNULL) {
            m_aoModels[i] = TNULL;
            lbl_801958A0->DestroyInstance(pModel);
        }
    }
}

void AWalkerGrabBeam::Fire(const TVector4 &a_rStart, ANTCharEntity *a_pOwner)
{
    m_pOwner = a_pOwner;
    {
        TVector4 vTarget = a_pOwner->m_pUnk16C->GetCentre();
        m_vUnk40 = vTarget;
    }
    m_iUnk7C = 1;
    m_fUnk80 = 0.25f;
    TVector4 vDirection = m_vUnk40 - a_rStart;
    TFLOAT fLength = vDirection.Magnitude() + 0.075f;
    vDirection.Normalise();

    void *pFilter = TNULL;
    if (m_pOwner != TNULL)
        pFilter = m_pOwner->m_pUnk20;
    // DEADLOCAL: 16 bytes of the original's frame that no instruction touches;
    // the function matches only with an unused local here. The type and name
    // are guesses, from TUnk7F1DC898Beam::Update, which declares and
    // uses this vector in the same place.
    TVector4 vHitPosition;
    ACollisionHitList oHits;
    if (ACollisionManager2::ms_pSingleton->CollideRay(a_rStart, vDirection, fLength, &oHits, pFilter,
                                                 TNULL, 0, -0x93, 0x27) != TNULL) {
        m_vUnk40 = a_rStart + vDirection * fLength;
    }

    TMatrix44 mTransform = TMatrix44::IDENTITY;
    mTransform.LookAtDirection(vDirection, TVector4::VEC_NEGY);
    *(TVector4 *)&mTransform.m_f41 = a_rStart;
    TVector4 vScale(1.0f, 0.0001f, 1.0f, 1.0f);
    for (TINT i = 0; i < 2; i++) {
        m_aoModels[i]->SetUnk20(vScale);
        m_aoModels[i]->SetBillboardUp(vDirection);
        m_aoModels[i]->SetMatrix(mTransform);
        m_aoModels[i]->SetVisible(1);
        m_aoModels[i]->SetOpacity(0.0f);
    }
    m_oEnd->SetPosition(a_rStart);
    m_oEnd->SetOpacity(0.0f);
    m_oEnd->SetVisible(1);
    m_iUnk84 = 0;
}

void AWalkerGrabBeam::Update(const TVector4 &a_rVec, TFLOAT a_fDeltaTime)
{
    if (m_iUnk7C == 0)
        return;
    m_fUnk80 -= a_fDeltaTime;
    switch (m_iUnk7C) {
    case 1:
        if (m_fUnk80 <= 0.0f) {
            m_iUnk7C = 2;
            m_fUnk80 = m_fUnk88;
            TVector4 vDirection = a_rVec - m_vUnk40;
            vDirection.Multiply(1.0f / vDirection.Magnitude());
            m_oEffect.Init(m_vUnk40, vDirection);
            CheckCharactersOnLine(a_rVec);
        }
        break;
    case 2:
        if (m_fUnk80 <= 0.0f) {
            m_iUnk7C = 3;
            m_fUnk80 = 0.25f;
            m_oEffect.Stop();
            if (m_iUnk84 == 0) {
                TClass *pClass = &AWalker::ms_oClass;
                if (m_pOwner->GetClass()->IsA(pClass))
                    m_pOwner->FindComponent<AWalkerSchedule>()->OnCatchMissed();
            }
        } else {
            CheckCharactersOnLine(a_rVec);
        }
        break;
    default:
        if (m_fUnk80 <= 0.0f) {
            m_iUnk7C = 0;
            m_aoModels[0]->SetVisible(0);
            m_aoModels[1]->SetVisible(0);
            m_oEnd->SetVisible(0);
            return;
        }
        break;
    }

    StretchModels(a_rVec, a_fDeltaTime);
    switch (m_iUnk7C) {
    case 1: {
        TFLOAT fFade = 1.0f - m_fUnk80 * 4.0f;
        m_aoModels[0]->SetOpacity(fFade);
        m_aoModels[1]->SetOpacity(fFade);
        m_oEnd->SetOpacity(fFade);
        break;
    }
    case 2: {
        m_oEffect.SetPosition(m_vUnk40);
        TVector4 vDirection = a_rVec - m_vUnk40;
        vDirection.Multiply(1.0f / vDirection.Magnitude());
        m_oEffect.SetDirection(vDirection);
        m_oEffect.TUnk7F1DB0E0::Update(a_fDeltaTime);
        break;
    }
    default: {
        TFLOAT fFade = m_fUnk80 * 4.0f;
        m_aoModels[0]->SetOpacity(fFade);
        m_aoModels[1]->SetOpacity(fFade);
        m_oEnd->SetOpacity(fFade);
        break;
    }
    }
}

void AWalkerGrabBeam::CheckCharactersOnLine(TVector4 a_vTarget)
{
    if (m_iUnk84 != 0)
        return;

    ANTCharEntity *pEntity = TNULL;
    TVector4 vLeft = a_vTarget;
    TVector4 vRight = a_vTarget;
    TVector4 vDirection = m_vUnk40 - a_vTarget;
    TFLOAT fLength = vDirection.Magnitude() + 0.075f;
    vDirection.Normalise();
    TVector4 vSide = vDirection;
    vSide *= 0.4f;
    vSide.RotateY(-lbl_801984CC);
    vLeft += vSide;
    vSide.RotateY(lbl_801984C8);
    vRight += vSide;

    void *pFilter = TNULL;
    if (m_pOwner != TNULL)
        pFilter = m_pOwner->m_pUnk20;
    ACollisionHitList oHits;
    TUnk7F063540WaterBombResult *pHitA = (TUnk7F063540WaterBombResult *)ACollisionManager2::ms_pSingleton->CollideRay(
        a_vTarget, vDirection, fLength, &oHits, pFilter, TNULL, 0, -0x93, 0x27);
    fLength = vDirection.Magnitude() + 0.075f;
    TUnk7F063540WaterBombResult *pHitB = (TUnk7F063540WaterBombResult *)ACollisionManager2::ms_pSingleton->CollideRay(
        vLeft, vDirection, fLength, &oHits, pFilter, TNULL, 0, -0x93, 0x27);
    fLength = vDirection.Magnitude() + 0.075f;
    TUnk7F063540WaterBombResult *pHitC = (TUnk7F063540WaterBombResult *)ACollisionManager2::ms_pSingleton->CollideRay(
        vRight, vDirection, fLength, &oHits, pFilter, TNULL, 0, -0x93, 0x27);

    if (pHitA != TNULL) {
        TClass *pClass = &ANTCharEntity::ms_oClass;
        if (pHitA->m_pUnk34->GetClass()->IsA(pClass)) {
            pEntity = (ANTCharEntity *)((TUINT8 *)pHitA->m_pUnk34 - 0x18);
            goto found;
        }
    }
    if (pHitB != TNULL) {
        TClass *pClass = &ANTCharEntity::ms_oClass;
        if (pHitB->m_pUnk34->GetClass()->IsA(pClass)) {
            pEntity = (ANTCharEntity *)((TUINT8 *)pHitB->m_pUnk34 - 0x18);
            goto found;
        }
    }
    if (pHitC != TNULL) {
        TClass *pClass = &ANTCharEntity::ms_oClass;
        if (pHitC->m_pUnk34->GetClass()->IsA(pClass))
            pEntity = (ANTCharEntity *)((TUINT8 *)pHitC->m_pUnk34 - 0x18);
    }
found:
    if (pEntity != TNULL) {
        TClass *pPlayerClass = &APlayerEntity::ms_oClass;
        if (pEntity->GetClass()->IsA(pPlayerClass)) {
            APlayerEntity *pPlayer = (APlayerEntity *)pEntity;
            if (pPlayer->GetShield()->IsUp() == 0) {
                ((AWalker *)((TUINT8 *)m_pOwner - 0x10))->SetCaughtPlayer(1, (TINT)pEntity);
                m_iUnk84 = 1;
                return;
            }
        }
        TClass *pEnemyClass = &AEnemy::ms_oClass;
        if (pEntity->GetClass()->IsA(pEnemyClass) && pEntity->m_iUnk2B4 != 0) {
            ((APlayerEntity *)(void *)pEntity->m_pUnk2B8)->EndPossession();
            m_iUnk84 = 1;
        }
    }
}

// The two stretch weights (.sdata2: a file-level table; a function-local
// one would also leave its initialiser in .rodata).
static const TFLOAT s_afUnk7F1DB3D8Weights[2] = {0.5f, 1.0f};

void AWalkerGrabBeam::StretchModels(const TVector4 &a_rTarget, TFLOAT a_fDeltaTime)
{
    TVector4 vDirection = m_vUnk40 - a_rTarget;
    TFLOAT fLength = vDirection.Magnitude();
    vDirection.Normalise();
    TFLOAT fStretch = fLength * 0.33333334f;
    for (TINT i = 0; i < 2; i++) {
        m_aoValues[i].Set(s_afUnk7F1DB3D8Weights[i] / fStretch, 0.0f);
        m_aoValues[i].Update(a_fDeltaTime);
    }
    TFLOAT fMin = 0.0001f;
    TVector4 vScale(1.0f, TMath::Max(fMin, fStretch), 1.0f, 1.0f);
    TUnk7F1F6E64 *pValue = m_aoValues;
    for (TINT i = 0; i < 2; i++) {
        m_aoModels[i]->SetUnk20(vScale);
        m_aoModels[i]->SetBillboardUp(vDirection);
        m_aoModels[i]->SetPosition(a_rTarget);
        m_aoModels[i]->SetFXMeshValues(pValue->m_fUnk0, 0, pValue->m_fUnk4, 0);
        pValue++;
    }
    m_oEnd->SetPosition(a_rTarget);
}

void AWalkerGrabBeam::UpdateBillboards()
{
    for (TINT i = 0; i < 2; i++)
        m_aoModels[i]->UpdateBillboard();
    m_oEnd->UpdateBillboard();
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT Unk7F1DB3D8_StrippedConstant()
{
    return -1.0f;
}

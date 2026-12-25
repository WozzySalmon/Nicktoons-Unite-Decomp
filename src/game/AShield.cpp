// Unit 0x7F1EC14C-0x7F1ED53C (was game/Unk7F1EC14C.cpp): AShield
// (include/game/AShield.h), the base of the game's shields.

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc", although no code in this unit uses them.
#include "toshi/TTextureFactory.h"
#include "game/AShield.h"
#include "game/ANamedAnimationSet.h"
#include "game/AAnimatableObject.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ATimmyWeapon.h"
#include "game/AModelInstance.h"
#include "game/ASoundManager.h"
#include "game/APlayerEntity.h"
#include "game/AGameplayData.h"
#include "game/AShieldEffect.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

TINT GetAttackDamage(TINT a_iUnk) __asm__("GetAttackDamage__Fi");
TBOOL IsEnemyAttack(TINT a_iUnk) __asm__("IsEnemyAttack__Fi");

extern TPString8 g_strAnimLoop;
extern T2GlobalAllocator g_oGlobalAllocator;
extern const TFLOAT g_fShieldForwardOffset;
extern const TFLOAT g_fShieldRaisedOpacity;

TDEFINE_CLASS_NORUNTIME(AShield, ANTWorldEntityAnimated, 0x10000, 1);

AShield::AShield(const TPString8 &a_rName, const TString8 &a_rGlowName, void *a_pOwner, TFLOAT a_fUnk)
    : ANTWorldEntityAnimated(a_rName), m_iShieldUp(0), m_pProtected(static_cast<ANTWorldEntity *>(a_pOwner)), m_iPhase(0),
      m_iSound(-1), m_iHumCue(-1), m_fSize(a_fUnk)
{
    ANTWorldEntityAnimated::SetMatrix(TMatrix44::IDENTITY);
    m_pCollision = new ACollisionObject(static_cast<TObject *>(this), 0);

    ACollisionModelSet *pSet;
    {
        TRef<AModelInstance> oModel1(m_pAnimatable->GetModelRef());
        pSet = oModel1->m_pModel->m_pCollision;
    }
    if (pSet) {
        ACollisionModelInstance *pList = new ACollisionModelInstance();
        {
            TRef<AModelInstance> oModel2(m_pAnimatable->GetModelRef());
            pList->Create(pSet, (AModelInstanceView *)oModel2->m_pSceneObject);
        }
        m_pCollision->m_pList = pList;
    }

    SetHalfSize(TVector4(g_fShieldForwardOffset, g_fShieldForwardOffset, g_fShieldForwardOffset, 1.0f));
    ANTWorldEntityAnimated::SetVisible(0);
    m_pAnimatable->GetModelRef()->SetBlendModeAlpha();
    m_pAnimatable->GetModelRef()->SetFXMaterialFlag(1);
    TVector4 vUnk(a_fUnk, a_fUnk, a_fUnk, 1.0f);
    m_pAnimatable->GetModelRef()->SetScale(vUnk);

    CreateAnimations();

    m_pModel168 = (AModelInstance *)AModelManagerView::ms_pSingleton->CreateInstance(a_rGlowName);
    m_pModel168->SetMatrix(TMatrix44::IDENTITY);
    m_pModel168->m_iFlags |= 0x10;
    m_pModel168->SetVisible(0);
    m_pModel168->SetBlendModeAlpha();
    m_pModel168->SetFXMaterialFlag(1);
    m_pModel168->SetScale(vUnk);
    SetInHash(0);
}

AShield::~AShield()
{
    SetHumSound(0);
    if (m_pModel168) {
        AModelInstance *pModel = m_pModel168.Get();
        m_pModel168 = TNULL;
        AModelManagerView::ms_pSingleton->DestroyInstance((AModelInstanceHolderView *)pModel);
    }
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimatable->m_oAnimations.m_pNamedAnimationSet);
        oSet->RemoveAnimation(m_pAnimation);
    }
    if (m_pAnimation)
        delete m_pAnimation;
    if (m_pCollision->m_pList)
        m_pCollision->m_pList->Destruct(3);
    delete m_pCollision;
}

void AShield::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet().Get();
    m_pAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pAnimation->Create(&g_strAnimLoop, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pAnimation);
}

void AShield::SetHalfSize(const TVector4 &a_rcColour)
{
    m_pCollision->m_vHalfSize = a_rcColour;
    ANTWorldEntity::SetHalfSize(a_rcColour);
}

void AShield::Raise()
{
    m_pAnimatable->PlayAnimation(g_strAnimLoop);
    m_iShieldUp = 1;
    SetVisible(1);
    m_pCollision->m_iFlags = 0x20;
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->SetOpacity(g_fShieldRaisedOpacity);
    }
    FollowOwner();
    m_pModel168->SetVisible(1);
    SetInHash(1);
    SetHumSound(1);
}

void AShield::Lower()
{
    SetHumSound(0);
    SetInHash(0);
    m_iShieldUp = 0;
    SetVisible(0);
    m_pCollision->m_iFlags = 0;
    m_pModel168->SetVisible(0);
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        (*pp++)->Stop();
    } while (--i);
    m_pAnimatable->KillAllAnimations();
}

void AShield::SetHumSound(TBOOL a_bSet)
{
    if (a_bSet == 1) {
        if (m_iHumCue != -1 && m_iSound == -1)
            m_iSound = ASoundManager::ms_pSingleton->PlayCue3D(m_iHumCue, *(TVector3 *)&m_vTranslation, -1.0f);
    } else if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound);
        m_iSound = -1;
    }
}

void AShield::OnShieldBroken(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
{
    ANTWorldEntity *pOwner = m_pProtected;
    Lower();
    static_cast<APlayerEntity *>(pOwner)->AddEnergy(-5);
    static_cast<APlayerEntity *>(pOwner)->SetShielding(0);
    pOwner->SetState(2, -1.0f);
}

void AShield::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iShieldUp != 0) {
        TObject *pObject = static_cast<TObject *>(a_pUnk);
        if (!pObject->IsA(&APlayerEntity::ms_oClass) && !HasEffectFor(a_pUnk)) {
            AShieldEffect *pEffect = FindFreeEffect();
            if (pEffect) {
                TVector4 v(m_vTranslation);
                v.y += m_fSize * -0.65f;
                pEffect->Start(v, a_pOut, a_pUnk);
                if (m_pProtected->IsA(&APlayerEntity::ms_oClass)) {
                    if (IsEnemyAttack(a_iUnk) == 1) {
                        TINT iDamage = -(TINT)((TFLOAT)GetAttackDamage(a_iUnk) * AGameplayData::ms_pSingleton->m_pGeneral->m_fEnergyPerDamage);
                        static_cast<APlayerEntity *>(m_pProtected)->AddEnergy(iDamage);
                    }
                    if (a_iUnk == 0x4A) {
                        TVector4 vDirection = *a_pOut - v;
                        vDirection.Normalise();
                        TVector4 vHit = v + vDirection * g_fShieldForwardOffset;
                        OnShieldBroken(vHit, vDirection);
                    }
                }
            }
        }
    }
}

void AShield::UpdateHumSound()
{
    if (m_pProtected->m_iLOD == 2) {
        SetHumSound(0);
    } else if (m_iShieldUp == 1) {
        SetHumSound(1);
    }
}

void AShield::Tick(TFLOAT a_fDeltaTime)
{
    UpdateHumSound();
    FollowOwner();
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    TFLOAT fLargest = m_apEffects[0]->GetOpacity();
    for (TINT i = 1; i < 3; i++) {
        TFLOAT f = m_apEffects[i]->GetOpacity();
        if (fLargest < f)
            fLargest = f;
    }
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->SetOpacity(fLargest);
    }
    for (TINT i = 0; i < 3; i++)
        m_apEffects[i]->Update(a_fDeltaTime);
}

AShieldEffect *AShield::FindFreeEffect()
{
    for (TINT i = 0; i < 3; i++) {
        AShieldEffect *pEffect = m_apEffects[i];
        if (pEffect->m_iRunning == 0)
            return pEffect;
    }
    return TNULL;
}

TBOOL AShield::HasEffectFor(void *a_pUnk)
{
    for (TINT i = 0; i < 3; i++) {
        if (m_apEffects[i]->m_iAttacker == (TINT)a_pUnk)
            return 1;
    }
    return 0;
}

void AShield::SetPosition(const TVector4 &a_rcPosition)
{
    ANTWorldEntityAnimated::SetPosition(a_rcPosition);
    TVector4 v(a_rcPosition);
    v.y += m_fSize * -0.65f;
    m_pCollision->m_vCentre = v;
    m_pModel168->SetPosition(v);
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        if ((*pp)->m_iRunning != 0)
            (*pp)->SetPosition(v);
        pp++;
    } while (--i);
}

void AShield::PreRenderUpdate()
{
    ANTWorldEntityAnimated::PreRenderUpdate();
    m_pModel168->UpdateBillboard();
}

void AShield::FollowOwner()
{
    TVector4 vOffset;
    static_cast<ANTWorldEntityAnimated *>(m_pProtected)->GetShieldOffset(vOffset);
    SetPosition(m_pProtected->m_vTranslation + vOffset);
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT AShield_StrippedMinusOne() { return -1.0f; }

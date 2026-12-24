#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AWeaponRemedy.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AGameplayData.h"
#include "game/AModelManager.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AProjectileManager.h"
#include "game/AWeaponManager.h"
#include "game/AEntityHash.h"
#include "game/APowerupEffectManager.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "toshi/TRandom.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/TUnk7F16D5C4.h"

extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");
extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");
extern const TFLOAT lbl_801984CC __asm__("lbl_801984CC");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

extern TPString8 g_strAnimIdle __asm__("g_strAnimIdle");
extern TPString8 g_strAnimLoop __asm__("g_strAnimLoop");
extern TPString8 g_strAnimOpen __asm__("g_strAnimOpen");
extern TPString8 g_strDropglowMegahealth __asm__("g_strDropglowMegahealth");
extern TPString8 g_strRemedyRain __asm__("g_strRemedyRain");
extern TPString8 g_strRemedySparks __asm__("g_strRemedySparks");

extern T2GlobalAllocator lbl_80197624;

TClass *AWeaponRemedy::GetClass() const { return &ms_oClass; }
TObject *AWeaponRemedy::CreateTObject() { return TNULL; }
TObject *AWeaponRemedy::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }
void AWeaponRemedy::InitialiseClass() {}
void AWeaponRemedy::DeinitialiseClass() {}

AWeaponRemedy::AWeaponRemedy(TPString8 *a_pString)
    : m_oGroundParticle(AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyGroundSize, TVector4(0.812f, 0.996f, 0.004f, 1.0f), 0.0f)
    , m_pEffect1(TNULL)
    , m_pEffect2(TNULL)
    , m_pEmitter(TNULL)
    , m_pGlowModel(TNULL)
    , m_oUnk90(
          AGameplayData::ms_pSingleton->m_pEffects->m_fRemedySwing,
          AGameplayData::ms_pSingleton->m_pEffects->m_fRemedySwingPull,
          30.0f)
    , m_pAnimatable(TNULL)
    , m_pAnimation(TNULL)
    , m_pUnkB0(TNULL)
    , m_pUnkB4(TNULL)
    , m_iRemedyState(0)
    , m_iUnkC0(0)
    , m_fUnkC4(0.0f)
    , m_fUnkC8(0.0f)
{

    AAnimatableObjectManagerView *pManager = AAnimatableObjectManagerView::ms_pSingleton;
    void *pObj = pManager->FindType(a_pString);
    if (pObj == TNULL) {
        m_pAnimatable = (AAnimatableObject *)pManager->CreateObjectFromModel(a_pString->GetString(), 0, 0);
    }
    else {
        m_pAnimatable = (AAnimatableObject *)pManager->CreateObjectFromType(pObj, 0, 0);
    }

    {
        TRef<AModelInstance> pModel;
        pModel = m_pAnimatable->GetModelInstance();
        pModel->Unk7F05D0AC();
    }

    AModelManager *pModelManager = lbl_801958A0;
    {
        TString8 oName("fx_glowremedy", 0);
        m_pGlowModel = pModelManager->CreateInstance(oName);
    }

    m_pGlowModel->SetMatrix(TMatrix44::IDENTITY);
    m_pGlowModel->SetVisible(0);
    m_pGlowModel->SetBlendModeAlpha();
    m_pGlowModel->m_iFlags |= 0x10;

    m_pGlowModel->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 1.0f));

    m_pGlowModel->SetScale(TVector4(AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyGlowWidth,
                                  AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyGlowHeight,
                                  AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyGlowWidth, 1.0f));

    SetRemedyVisible(0);
    CreateAnimations();
    m_pAnimatable->PlayAnimation(g_strAnimIdle);
}

AWeaponRemedy::~AWeaponRemedy()
{
    AModelInstance *pOld = m_pGlowModel;
    if (pOld != TNULL) {
        m_pGlowModel = TNULL;
        lbl_801958A0->DestroyInstance(pOld);
    }

    if (m_pAnimatable != TNULL) {
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pAnimatable);
        m_pAnimatable = TNULL;
    }
}

void AWeaponRemedy::OnOpened()
{
    if (m_iRemedyState == 2) {
        m_iRemedyState = 1;
        m_fUnkC8 = 0.0f;
        m_fUnkCC = AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyStartTime;
    }
}

void AWeaponRemedy::EndRemedy()
{
    m_iRemedyState = 0;
    SetRemedyVisible(0);
}

void AWeaponRemedy::CancelRemedy()
{
    if (m_iRemedyState != 0) {
        m_iRemedyState = 0;
        SetRemedyActive(0);
    }
}

void AWeaponRemedy::SetOwner(void *a_pEntity)
{
    m_iUnkBC = ((ANTWorldEntityAnimated *)a_pEntity)->m_pAnimD0->GetModelRef()->GetBone(TString8("ch_r_locator", 0));
    m_pEntity = a_pEntity;
}

void AWeaponRemedy::SetLocatorBone(TINT a_iUnk)
{
    m_iUnkBC = a_iUnk;
}

void AWeaponRemedy::ResetLocatorBone()
{
    m_iUnkBC = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimD0->GetModelRef()->GetBone(TString8("ch_r_locator", 0));
}

void AWeaponRemedy::UpdateGlowBillboard()
{
    m_pGlowModel->UpdateBillboard();
}

void AWeaponRemedy::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnkC0 != 0) {
        TMatrix44 oMat;
        {
            TRef<AModelInstance> oModel(((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimD0->GetModelRef());
            oModel->GetBoneMatrix(m_iUnkBC, oMat);
        }

        oMat.RotateZ2(lbl_801984C8);
        oMat.RotateY2(lbl_801984CC);

        {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->SetMatrix(oMat);
        }

        if (m_oGroundParticle.HasParticle())
            m_oGroundParticle.UpdateAt(oMat.GetTranslation(), a_fDeltaTime);

        {
            AOscillatingValue *pGlow = &m_oUnk90;
            pGlow->Update(a_fDeltaTime);

            TFLOAT f118 = AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyGlowWidth;
            TFLOAT f11C = AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyGlowHeight;
            TFLOAT fScale = (pGlow->m_fValue + 1.0f) * f118;
            TVector4 vScale;
            vScale.x = fScale;
            vScale.y = f11C;
            vScale.z = fScale;
            vScale.w = 1.0f;
            m_pGlowModel->SetScale(vScale);
        }

        m_pGlowModel->SetPosition(oMat.GetTranslation());

        switch (m_iRemedyState) {
        case 0:
            break;
        case 2:
            if (m_pAnimatable->IsAnimationDone(g_strAnimOpen) == 1 || m_pAnimatable->IsPlayingAnimation(g_strAnimOpen) == TNULL) {
                OnOpened();
                m_pAnimatable->StopAnimation(g_strAnimOpen);
                m_pAnimatable->PlayAnimation(g_strAnimLoop);
            }
            break;
        case 1: {
            m_fUnkC4 += a_fDeltaTime;
            if (m_fUnkC4 >= 0.5f) {
                TUINT32 uCount;
                AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(
                    &((ANTWorldEntity *)m_pEntity)->m_vTranslation, 2.0f, &uCount, TNULL, 0, 500, 0);
                TINT iLevel = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(13), 13);
                for (TUINT32 i = 0; i < uCount; i++) {
                    if (pResults[i].m_pEntity->IsA(&APlayerEntity::ms_oClass)) {
                        APlayerEntity *pPlayer = (APlayerEntity *)pResults[i].m_pEntity;
                        APowerupEffectManager::ms_pSingleton->StartEffect(5, pPlayer);
                        switch (iLevel) {
                        case 0:
                            pPlayer->AddLife((TINT)(AGameplayData::ms_pSingleton->m_pWeapons->m_iRemedyLife1 * m_fUnkC4));
                            break;
                        case 1:
                            pPlayer->AddLife((TINT)(AGameplayData::ms_pSingleton->m_pWeapons->m_iRemedyLife2 * m_fUnkC4));
                            break;
                        case 2:
                            pPlayer->AddLife((TINT)(AGameplayData::ms_pSingleton->m_pWeapons->m_iRemedyLife3 * m_fUnkC4));
                            break;
                        }
                    }
                }
                ((APlayerEntity *)m_pEntity)
                    ->AddEnergy(-(TINT)(AWeaponManager::ms_pSingleton->GetEnergyCost(GetWeaponType(), 1) * m_fUnkC4));
                m_fUnkC4 = 0.0f;
            }

            m_fUnkC8 -= a_fDeltaTime;
            if (m_fUnkC8 <= 0.0f) {
                // DEADLOCAL: nothing touches 0x60-0x9F of the original's frame; the
                // type and name are guesses.
                TMatrix44 mUnused;
                TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
                m_fUnkC8 = pRandom->GetFloatMinMax(AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyMinTime,
                                                   AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyMaxTime);
                TFLOAT fRangeX = AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyRangeX;
                TFLOAT fRangeZ = AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyRangeZ;
                TFLOAT fX = pRandom->GetFloatMinMax(-fRangeX, fRangeX);
                TFLOAT fZ = pRandom->GetFloatMinMax(-fRangeZ, fRangeZ);
                TVector4 vStart(fX, 0.0f, fZ, 1.0f);
                TMatrix44::TransformVector(vStart, oMat, vStart);

                TVector4 vVelocity = TVector4::VEC_NEGY;
                vVelocity *= pRandom->GetFloatMinMax(AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyMinSpeed,
                                                     AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyMaxSpeed);
                TFLOAT fSpread = AGameplayData::ms_pSingleton->m_pEffects->m_fRemedySpread;
                vVelocity.RotateX(pRandom->GetFloatMinMax(-fSpread, fSpread));
                TFLOAT fTwoPi = lbl_801984D0;
                vVelocity.RotateY(fTwoPi * pRandom->GetFloat());

                AProjectileManager::ms_pSingleton->Fire(1, vStart, vVelocity);
            }

            if (m_pEmitter == TNULL) {
                AParticleSystemGeneric *pEff = static_cast<AParticleSystemGeneric *>(
                    AParticleManager::ms_pSingleton->StartEffect(g_strRemedySparks, TVector4::VEC_ZERO, TVector4::VEC_POSY, 1));
                if (pEff != TNULL)
                    m_pEmitter = pEff->GetEmitter(g_strRemedySparks);
            }
            if (m_pEmitter != TNULL) {
                m_pEmitter->m_pData->m_pSystem->m_vPosition = oMat.GetTranslation();
                TVector4 vDir = oMat.AsBasisVector4(BASISVECTOR_UP);
                vDir.Negate3();
                m_pEmitter->m_pData->SetVelocity(vDir);
            }

            if (m_fUnkCC > 0.0f) {
                m_fUnkCC -= a_fDeltaTime;
                if (m_fUnkCC <= 0.0f)
                    m_pEffect2 = static_cast<AParticleSystemGeneric *>(AParticleManager::ms_pSingleton->StartEffect(
                        g_strRemedyRain, TVector4::VEC_ZERO, TVector4::VEC_POSY, 1));
                if (m_fUnkCC > 0.0f)
                    break;
            }
            if (m_pEffect2 != TNULL) {
                TVector4 vEffect = oMat.GetTranslation();
                vEffect.y += AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyEffectHeight;
                m_pEffect2->SetPosition(vEffect);
            }
            break;
        }
        default:
            break;
        }
    }
}

void AWeaponRemedy::SetRemedyActive(TINT a_iUnk)
{
    m_iUnkC0 = a_iUnk;
    if (a_iUnk == 1) {
        m_pAnimatable->PlayAnimation(g_strAnimIdle);
        m_fUnkC4 = -AGameplayData::ms_pSingleton->m_pEffects->m_fRemedyStartTime;
        return;
    }
    SetRemedyVisible(0);
    if (m_pEffect1 != TNULL) {
        AGroundParticle *pUnk10 = &m_oGroundParticle;
        TBOOL bUnk = (pUnk10->m_pParticle != 0) ? TTRUE : TFALSE;
        if (bUnk == TTRUE) {
            pUnk10->ReleaseParticle();
        }
        m_pEffect1->Kill();
        m_pEffect1 = TNULL;
        m_pGlowModel->SetVisible(0);
        if (m_pEmitter != TNULL) {
            m_pEmitter->m_pData->m_pSystem->StopEmitting(0, 1);
            m_pEmitter = TNULL;
        }
        if (m_pEffect2 != TNULL) {
            m_pEffect2->StopEmitting(0, 1);
            m_pEffect2 = TNULL;
        }
    }
}

void AWeaponRemedy::StartHealBeam()
{
    m_pAnimatable->StopAnimation(g_strAnimIdle);
    m_pAnimatable->PlayAnimation(g_strAnimOpen);
    m_iRemedyState = 2;
    m_pEffect1 = static_cast<AParticleSystemGeneric *>(AParticleManager::ms_pSingleton->StartEffect(g_strDropglowMegahealth, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1));
    if (m_pEffect1 != TNULL) {
        AParticle *pParticle = m_pEffect1->GetEmitter(g_strDropglowMegahealth)->EmitOne();
        if (pParticle != TNULL) {
            m_oGroundParticle.SetParticle(pParticle);
        }
    }
    m_pGlowModel->SetVisible(1);
}

void AWeaponRemedy::SetRemedyVisible(TINT a_iUnk)
{
    if (a_iUnk == 1 && m_iUnkC0 == 1) {
        m_pAnimatable->SetVisible(1);
        return;
    }
    m_pAnimatable->SetVisible(0);
}

void AWeaponRemedy::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pUnkB4 = new ANamedAnimation(&lbl_80197624);
    ANamedAnimationSettings oUnk;
    oUnk.m_iUnk10 = 0;
    m_pUnkB4->Create(&g_strAnimIdle, m_pAnimatable->GetModelRef()->GetSkeleton(), oUnk);
    pSet->AddAnimation(m_pUnkB4);

    m_pUnkB0 = new ANamedAnimation(&lbl_80197624);
    oUnk.m_iUnk10 = 0;
    m_pUnkB0->Create(&g_strAnimLoop, m_pAnimatable->GetModelRef()->GetSkeleton(), oUnk);
    pSet->AddAnimation(m_pUnkB0);

    m_pAnimation = new ANamedAnimation(&lbl_80197624);
    oUnk.m_iUnk10 = 0;
    m_pAnimation->Create(&g_strAnimOpen, m_pAnimatable->GetModelRef()->GetSkeleton(), oUnk);
    pSet->AddAnimation(m_pAnimation);
}

TClass AWeaponRemedy::ms_oClass("AWeaponRemedy", &TObject::ms_oClass, AWeaponRemedy::CreateTObject,
                                 AWeaponRemedy::CreateTObjectInPlace, AWeaponRemedy::InitialiseClass,
                                 AWeaponRemedy::DeinitialiseClass, 0x10000, sizeof(AWeaponRemedy), 1);

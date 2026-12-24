#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AWeaponRemedy.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F05EF50.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C40.h"
#include "game/AEntityHash.h"
#include "game/TUnk7F1F9CB0.h"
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

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");
extern const TFLOAT lbl_801984CC __asm__("lbl_801984CC");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

extern TPString8 lbl_80196E58 __asm__("lbl_80196E58");
extern TPString8 lbl_80196E60 __asm__("lbl_80196E60");
extern TPString8 lbl_80196E74 __asm__("lbl_80196E74");
extern TPString8 lbl_80196F40 __asm__("lbl_80196F40");
extern TPString8 lbl_801971E0 __asm__("lbl_801971E0");
extern TPString8 lbl_801971E4 __asm__("lbl_801971E4");

extern T2GlobalAllocator lbl_80197624;

TClass *AWeaponRemedy::GetClass() const { return &ms_oClass; }
TObject *AWeaponRemedy::CreateTObject() { return TNULL; }
TObject *AWeaponRemedy::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }
void AWeaponRemedy::InitialiseClass() {}
void AWeaponRemedy::DeinitialiseClass() {}

AWeaponRemedy::AWeaponRemedy(TPString8 *a_pString)
    : m_oUnk10(TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk114, TVector4(0.812f, 0.996f, 0.004f, 1.0f), 0.0f)
    , m_pUnk80(TNULL)
    , m_pUnk84(TNULL)
    , m_pUnk88(TNULL)
    , m_pUnk8C(TNULL)
    , m_oUnk90(
          TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk130,
          TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk134,
          30.0f)
    , m_pUnkA8(TNULL)
    , m_pUnkAC(TNULL)
    , m_pUnkB0(TNULL)
    , m_pUnkB4(TNULL)
    , m_iUnkB8(0)
    , m_iUnkC0(0)
    , m_fUnkC4(0.0f)
    , m_fUnkC8(0.0f)
{

    TUnk80195678 *pManager = TUnk80195678::ms_pSingleton;
    void *pObj = pManager->FindType(a_pString);
    if (pObj == TNULL) {
        m_pUnkA8 = (AAnimatableObject *)pManager->CreateObjectFromModel(a_pString->GetString(), 0, 0);
    }
    else {
        m_pUnkA8 = (AAnimatableObject *)pManager->CreateObjectFromType(pObj, 0, 0);
    }

    {
        TRef<AModelInstance> pModel;
        pModel = m_pUnkA8->GetModelInstance();
        pModel->Unk7F05D0AC();
    }

    TUnk7F05EF50 *pModelManager = lbl_801958A0;
    {
        TString8 oName("fx_glowremedy", 0);
        m_pUnk8C = pModelManager->CreateInstance(oName);
    }

    m_pUnk8C->SetMatrix(TMatrix44::IDENTITY);
    m_pUnk8C->SetVisible(0);
    m_pUnk8C->SetBlendModeAlpha();
    m_pUnk8C->m_uiUnk14 |= 0x10;

    m_pUnk8C->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 1.0f));

    m_pUnk8C->SetUnk20(TVector4(TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk118,
                                  TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk11C,
                                  TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk118, 1.0f));

    SetRemedyVisible(0);
    CreateAnimations();
    m_pUnkA8->PlayAnimation(lbl_80196E58);
}

AWeaponRemedy::~AWeaponRemedy()
{
    AModelInstance *pOld = m_pUnk8C;
    if (pOld != TNULL) {
        m_pUnk8C = TNULL;
        lbl_801958A0->DestroyInstance(pOld);
    }

    if (m_pUnkA8 != TNULL) {
        TUnk80195678::ms_pSingleton->DestroyObject(m_pUnkA8);
        m_pUnkA8 = TNULL;
    }
}

void AWeaponRemedy::Unk7F1992F4()
{
    if (m_iUnkB8 == 2) {
        m_iUnkB8 = 1;
        m_fUnkC8 = 0.0f;
        m_fUnkCC = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk124;
    }
}

void AWeaponRemedy::EndRemedy()
{
    m_iUnkB8 = 0;
    SetRemedyVisible(0);
}

void AWeaponRemedy::CancelRemedy()
{
    if (m_iUnkB8 != 0) {
        m_iUnkB8 = 0;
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
    m_pUnk8C->UpdateBillboard();
}

void AWeaponRemedy::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnkC0 != 0) {
        TMatrix44 oMat;
        {
            TRef<AModelInstance> oModel(((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimD0->GetModelRef());
            oModel->GetBoneMatrix(m_iUnkBC, oMat);
        }

        oMat.Unk7F293358(lbl_801984C8);
        oMat.Unk7F2932B8(lbl_801984CC);

        {
            TRef<AModelInstance> oModel(m_pUnkA8->GetModelRef());
            oModel->SetMatrix(oMat);
        }

        if (m_oUnk10.HasParticle())
            m_oUnk10.Unk7F1E907C(oMat.GetTranslation(), a_fDeltaTime);

        {
            TUnk7F1E6C70 *pGlow = &m_oUnk90;
            pGlow->Unk7F1E6DA4(a_fDeltaTime);

            TFLOAT f118 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk118;
            TFLOAT f11C = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk11C;
            TFLOAT fScale = (pGlow->m_fUnk8 + 1.0f) * f118;
            TVector4 vScale;
            vScale.x = fScale;
            vScale.y = f11C;
            vScale.z = fScale;
            vScale.w = 1.0f;
            m_pUnk8C->SetUnk20(vScale);
        }

        m_pUnk8C->SetPosition(oMat.GetTranslation());

        switch (m_iUnkB8) {
        case 0:
            break;
        case 2:
            if (m_pUnkA8->IsAnimationDone(lbl_80196E74) == 1 || m_pUnkA8->IsPlayingAnimation(lbl_80196E74) == TNULL) {
                Unk7F1992F4();
                m_pUnkA8->StopAnimation(lbl_80196E74);
                m_pUnkA8->PlayAnimation(lbl_80196E60);
            }
            break;
        case 1: {
            m_fUnkC4 += a_fDeltaTime;
            if (m_fUnkC4 >= 0.5f) {
                TUINT32 uCount;
                AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(
                    &((ANTWorldEntity *)m_pEntity)->m_vTranslation, 2.0f, &uCount, TNULL, 0, 500, 0);
                TINT iLevel = TUnk80195C40::ms_pSingleton->GetLevel(TUnk80195C40::GetWeaponOwner(13), 13);
                for (TUINT32 i = 0; i < uCount; i++) {
                    if (pResults[i].m_pEntity->IsA(&APlayerEntity::ms_oClass)) {
                        APlayerEntity *pPlayer = (APlayerEntity *)pResults[i].m_pEntity;
                        TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(5, pPlayer);
                        switch (iLevel) {
                        case 0:
                            pPlayer->AddLife((TINT)(TUnk8019599C::ms_pSingleton->m_pUnk08->m_iUnk6C * m_fUnkC4));
                            break;
                        case 1:
                            pPlayer->AddLife((TINT)(TUnk8019599C::ms_pSingleton->m_pUnk08->m_iUnk70 * m_fUnkC4));
                            break;
                        case 2:
                            pPlayer->AddLife((TINT)(TUnk8019599C::ms_pSingleton->m_pUnk08->m_iUnk74 * m_fUnkC4));
                            break;
                        }
                    }
                }
                ((APlayerEntity *)m_pEntity)
                    ->AddEnergy(-(TINT)(TUnk80195C40::ms_pSingleton->GetEnergyCost(GetWeaponType(), 1) * m_fUnkC4));
                m_fUnkC4 = 0.0f;
            }

            m_fUnkC8 -= a_fDeltaTime;
            if (m_fUnkC8 <= 0.0f) {
                // DEADLOCAL: nothing touches 0x60-0x9F of the original's frame; the
                // type and name are guesses.
                TMatrix44 mUnused;
                TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
                m_fUnkC8 = pRandom->GetFloatMinMax(TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk100,
                                                   TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk104);
                TFLOAT fRangeX = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk128;
                TFLOAT fRangeZ = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk12C;
                TFLOAT fX = pRandom->GetFloatMinMax(-fRangeX, fRangeX);
                TFLOAT fZ = pRandom->GetFloatMinMax(-fRangeZ, fRangeZ);
                TVector4 vStart(fX, 0.0f, fZ, 1.0f);
                TMatrix44::TransformVector(vStart, oMat, vStart);

                TVector4 vVelocity = TVector4::VEC_NEGY;
                vVelocity *= pRandom->GetFloatMinMax(TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk10C,
                                                     TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk110);
                TFLOAT fSpread = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk108;
                vVelocity.RotateX(pRandom->GetFloatMinMax(-fSpread, fSpread));
                TFLOAT fTwoPi = lbl_801984D0;
                vVelocity.RotateY(fTwoPi * pRandom->GetFloat());

                TUnk80195C20::ms_pSingleton->Fire(1, vStart, vVelocity);
            }

            if (m_pUnk88 == TNULL) {
                AParticleSystemGeneric *pEff = static_cast<AParticleSystemGeneric *>(
                    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_801971E4, TVector4::VEC_ZERO, TVector4::VEC_POSY, 1));
                if (pEff != TNULL)
                    m_pUnk88 = pEff->GetEmitter(lbl_801971E4);
            }
            if (m_pUnk88 != TNULL) {
                m_pUnk88->m_pUnkC->m_pUnk0->m_vPosition = oMat.GetTranslation();
                TVector4 vDir = oMat.AsBasisVector4(BASISVECTOR_UP);
                vDir.Negate3();
                m_pUnk88->m_pUnkC->SetVelocity(vDir);
            }

            if (m_fUnkCC > 0.0f) {
                m_fUnkCC -= a_fDeltaTime;
                if (m_fUnkCC <= 0.0f)
                    m_pUnk84 = static_cast<AParticleSystemGeneric *>(TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                        lbl_801971E0, TVector4::VEC_ZERO, TVector4::VEC_POSY, 1));
                if (m_fUnkCC > 0.0f)
                    break;
            }
            if (m_pUnk84 != TNULL) {
                TVector4 vEffect = oMat.GetTranslation();
                vEffect.y += TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk120;
                m_pUnk84->SetPosition(vEffect);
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
        m_pUnkA8->PlayAnimation(lbl_80196E58);
        m_fUnkC4 = -TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk124;
        return;
    }
    SetRemedyVisible(0);
    if (m_pUnk80 != TNULL) {
        TUnk7F1E8F14 *pUnk10 = &m_oUnk10;
        TBOOL bUnk = (pUnk10->m_pParticle != 0) ? TTRUE : TFALSE;
        if (bUnk == TTRUE) {
            pUnk10->Unk7F1E8FDC();
        }
        m_pUnk80->Kill();
        m_pUnk80 = TNULL;
        m_pUnk8C->SetVisible(0);
        if (m_pUnk88 != TNULL) {
            m_pUnk88->m_pUnkC->m_pUnk0->StopEmitting(0, 1);
            m_pUnk88 = TNULL;
        }
        if (m_pUnk84 != TNULL) {
            m_pUnk84->StopEmitting(0, 1);
            m_pUnk84 = TNULL;
        }
    }
}

void AWeaponRemedy::StartHealBeam()
{
    m_pUnkA8->StopAnimation(lbl_80196E58);
    m_pUnkA8->PlayAnimation(lbl_80196E74);
    m_iUnkB8 = 2;
    m_pUnk80 = static_cast<AParticleSystemGeneric *>(TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1));
    if (m_pUnk80 != TNULL) {
        AParticle *pParticle = m_pUnk80->GetEmitter(lbl_80196F40)->EmitOne();
        if (pParticle != TNULL) {
            m_oUnk10.Unk7F1E8F50(pParticle);
        }
    }
    m_pUnk8C->SetVisible(1);
}

void AWeaponRemedy::SetRemedyVisible(TINT a_iUnk)
{
    if (a_iUnk == 1 && m_iUnkC0 == 1) {
        m_pUnkA8->SetVisible(1);
        return;
    }
    m_pUnkA8->SetVisible(0);
}

void AWeaponRemedy::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pUnkA8->m_oUnk18.GetNamedAnimationSet();

    m_pUnkB4 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oUnk;
    oUnk.m_iUnk10 = 0;
    m_pUnkB4->Create(&lbl_80196E58, m_pUnkA8->GetModelRef()->GetSkeleton(), oUnk);
    pSet->AddAnimation(m_pUnkB4);

    m_pUnkB0 = new TUnk7F022F6C(&lbl_80197624);
    oUnk.m_iUnk10 = 0;
    m_pUnkB0->Create(&lbl_80196E60, m_pUnkA8->GetModelRef()->GetSkeleton(), oUnk);
    pSet->AddAnimation(m_pUnkB0);

    m_pUnkAC = new TUnk7F022F6C(&lbl_80197624);
    oUnk.m_iUnk10 = 0;
    m_pUnkAC->Create(&lbl_80196E74, m_pUnkA8->GetModelRef()->GetSkeleton(), oUnk);
    pSet->AddAnimation(m_pUnkAC);
}

TClass AWeaponRemedy::ms_oClass("AWeaponRemedy", &TObject::ms_oClass, AWeaponRemedy::CreateTObject,
                                 AWeaponRemedy::CreateTObjectInPlace, AWeaponRemedy::InitialiseClass,
                                 AWeaponRemedy::DeinitialiseClass, 0x10000, sizeof(AWeaponRemedy), 1);
